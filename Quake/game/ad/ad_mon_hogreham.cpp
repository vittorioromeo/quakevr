// ad_mon_hogreham.cpp -- the game code of QuakeC's ad/ad_mon_hogreham.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hogreham.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon_hogre.h"
#include "decls/frikbot.h"
#include "gview/ad/ad_mon_hogreham.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int ad_hogreham_stand1 = 16248;
constexpr int ad_hogreham_stand2 = 16249;
constexpr int ad_hogreham_stand3 = 16250;
constexpr int ad_hogreham_stand4 = 16251;
constexpr int ad_hogreham_stand5 = 16252;
constexpr int ad_hogreham_stand6 = 16253;
constexpr int ad_hogreham_stand7 = 16254;
constexpr int ad_hogreham_stand8 = 16255;
constexpr int ad_hogreham_walk1 = 16256;
constexpr int ad_hogreham_walk2 = 16257;
constexpr int ad_hogreham_walk3 = 16258;
constexpr int ad_hogreham_walk4 = 16259;
constexpr int ad_hogreham_walk5 = 16260;
constexpr int ad_hogreham_walk6 = 16261;
constexpr int ad_hogreham_walk7 = 16262;
constexpr int ad_hogreham_walk8 = 16263;
constexpr int ad_hogreham_walk9 = 16264;
constexpr int ad_hogreham_walk10 = 16265;
constexpr int ad_hogreham_walk11 = 16266;
constexpr int ad_hogreham_walk12 = 16267;
constexpr int ad_hogreham_run1 = 16268;
constexpr int ad_hogreham_run2 = 16269;
constexpr int ad_hogreham_run3 = 16270;
constexpr int ad_hogreham_run4 = 16271;
constexpr int ad_hogreham_run5 = 16272;
constexpr int ad_hogreham_run6 = 16273;
constexpr int ad_hogreham_run7 = 16274;
constexpr int ad_hogreham_run8 = 16275;
constexpr int ad_hogreham_swing1 = 16276;
constexpr int ad_hogreham_swing2 = 16277;
constexpr int ad_hogreham_swing3 = 16278;
constexpr int ad_hogreham_swing4 = 16279;
constexpr int ad_hogreham_swing5 = 16280;
constexpr int ad_hogreham_swing6 = 16281;
constexpr int ad_hogreham_swing7 = 16282;
constexpr int ad_hogreham_swing8 = 16283;
constexpr int ad_hogreham_swing9 = 16284;
constexpr int ad_hogreham_swing10 = 16285;
constexpr int ad_hogreham_swing11 = 16286;
constexpr int ad_hogreham_swing12 = 16287;
constexpr int ad_hogreham_swing13 = 16288;
constexpr int ad_hogreham_swing14 = 16289;
constexpr int ad_hogreham_smash1 = 16290;
constexpr int ad_hogreham_smash2 = 16291;
constexpr int ad_hogreham_smash3 = 16292;
constexpr int ad_hogreham_smash4 = 16293;
constexpr int ad_hogreham_smash5 = 16294;
constexpr int ad_hogreham_smash6 = 16295;
constexpr int ad_hogreham_smash7 = 16296;
constexpr int ad_hogreham_smash8 = 16297;
constexpr int ad_hogreham_smash9 = 16298;
constexpr int ad_hogreham_smash10 = 16299;
constexpr int ad_hogreham_smash11 = 16300;
constexpr int ad_hogreham_smash12 = 16301;
constexpr int ad_hogreham_smash13 = 16302;
constexpr int ad_hogreham_smash14 = 16303;
constexpr int ad_hogreham_slam1 = 16304;
constexpr int ad_hogreham_slam2 = 16305;
constexpr int ad_hogreham_slam3 = 16306;
constexpr int ad_hogreham_slam4 = 16307;
constexpr int ad_hogreham_slam5 = 16308;
constexpr int ad_hogreham_slam6 = 16309;
constexpr int ad_hogreham_slam7 = 16310;
constexpr int ad_hogreham_slam8 = 16311;
constexpr int ad_hogreham_slam9 = 16312;
constexpr int ad_hogreham_slam10 = 16313;
constexpr int ad_hogreham_slam11 = 16314;
constexpr int ad_hogreham_slam12 = 16315;
constexpr int ad_hogreham_slam13 = 16316;
constexpr int ad_hogreham_slam14 = 16317;
constexpr int ad_hogreham_slam15 = 16318;
constexpr int ad_hogreham_slam16 = 16319;
constexpr int ad_hogreham_slam17 = 16320;
constexpr int ad_hogreham_melee = 16321;
constexpr int ad_hogreham_shoot1 = 16322;
constexpr int ad_hogreham_shoot2 = 16323;
constexpr int ad_hogreham_shoot3 = 16324;
constexpr int ad_hogreham_shoot4 = 16325;
constexpr int ad_hogreham_shoot5 = 16326;
constexpr int ad_hogreham_shoot6 = 16327;
constexpr int ad_hogreham_shoot7 = 16328;
constexpr int ad_hogreham_painA1 = 16329;
constexpr int ad_hogreham_painA2 = 16330;
constexpr int ad_hogreham_painA3 = 16331;
constexpr int ad_hogreham_painA4 = 16332;
constexpr int ad_hogreham_painA5 = 16333;
constexpr int ad_hogreham_painB1 = 16334;
constexpr int ad_hogreham_painB2 = 16335;
constexpr int ad_hogreham_painB3 = 16336;
constexpr int ad_hogreham_painB4 = 16337;
constexpr int ad_hogreham_painB5 = 16338;
constexpr int ad_hogreham_painB6 = 16339;
constexpr int ad_hogreham_painB7 = 16340;
constexpr int ad_hogreham_painB8 = 16341;
constexpr int ad_hogreham_painB9 = 16342;
constexpr int ad_hogreham_painB10 = 16343;
constexpr int ad_hogreham_painB11 = 16344;
constexpr int ad_hogreham_painB12 = 16345;
constexpr int ad_hogreham_painB13 = 16346;
constexpr int ad_hogreham_painC1 = 16347;
constexpr int ad_hogreham_painC2 = 16348;
constexpr int ad_hogreham_painC3 = 16349;
constexpr int ad_hogreham_painC4 = 16350;
constexpr int ad_hogreham_painC5 = 16351;
constexpr int ad_hogreham_painC6 = 16352;
constexpr int ad_hogreham_painC7 = 16353;
constexpr int ad_hogreham_painC8 = 16354;
constexpr int ad_hogreham_painC9 = 16355;
constexpr int ad_hogreham_painC10 = 16356;
constexpr int ad_hogreham_painC11 = 16357;
constexpr int ad_hogreham_painC12 = 16358;
constexpr int ad_hogreham_painC13 = 16359;
constexpr int ad_hogreham_painC14 = 16360;
constexpr int ad_hogreham_painC15 = 16361;
constexpr int ad_hogreham_painC16 = 16362;
constexpr int ad_hogreham_painC17 = 16363;
constexpr int ad_hogreham_pain = 16364;
constexpr int ad_hogreham_dieA1 = 16365;
constexpr int ad_hogreham_dieA2 = 16366;
constexpr int ad_hogreham_dieA3 = 16367;
constexpr int ad_hogreham_dieA4 = 16368;
constexpr int ad_hogreham_dieA5 = 16369;
constexpr int ad_hogreham_dieA6 = 16370;
constexpr int ad_hogreham_dieA7 = 16371;
constexpr int ad_hogreham_dieA8 = 16372;
constexpr int ad_hogreham_dieA9 = 16373;
constexpr int ad_hogreham_dieA10 = 16374;
constexpr int ad_hogreham_dieB1 = 16375;
constexpr int ad_hogreham_dieB2 = 16376;
constexpr int ad_hogreham_dieB3 = 16377;
constexpr int ad_hogreham_dieB4 = 16378;
constexpr int ad_hogreham_dieB5 = 16379;
constexpr int ad_hogreham_dieB6 = 16380;
constexpr int ad_hogreham_dieB7 = 16381;
constexpr int ad_hogreham_dieB8 = 16382;
constexpr int ad_hogreham_dieB9 = 16383;
constexpr int ad_hogreham_dieB10 = 16384;
constexpr int ad_hogreham_dieB11 = 16385;
constexpr int ad_hogreham_dieB12 = 16386;
constexpr int ad_hogreham_dieB13 = 16387;
constexpr int ad_hogreham_dieB14 = 16388;
constexpr int ad_hogreham_die = 16389;
constexpr int ad_hogreham_sound = 16390;
constexpr int ad_hogreham_wakeup1a = 16391;
constexpr int ad_hogreham_wakeup2a = 16392;
constexpr int ad_hogreham_wakeup3a = 16393;
constexpr int ad_hogreham_wakeup4a = 16394;
constexpr int ad_hogreham_wakeup5a = 16395;
constexpr int ad_hogreham_wakeup6a = 16396;
constexpr int ad_hogreham_wakeup7a = 16397;
constexpr int ad_hogreham_wakeup8a = 16398;
constexpr int ad_hogreham_wakeup9a = 16399;
constexpr int ad_monster_hogreham = 16400;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_hogreham.qc:73
void ad_hogreham_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand1, 2);
	// void() ad_hogreham_stand1 =[ $stand1, ad_hogreham_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_hogreham_stand2);
	QCPP_CALL(571995, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(571996, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogreham.qc:74
void ad_hogreham_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand2, 2);
	// void() ad_hogreham_stand2 =[ $stand2, ad_hogreham_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_hogreham_stand3);
	QCPP_CALL(571999, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogreham.qc:75
void ad_hogreham_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand3, 2);
	// void() ad_hogreham_stand3 =[ $stand3, ad_hogreham_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_hogreham_stand4);
	QCPP_CALL(572002, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogreham.qc:76
void ad_hogreham_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand4, 2);
	// void() ad_hogreham_stand4 =[ $stand4, ad_hogreham_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_hogreham_stand5);
	QCPP_CALL(572005, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogreham.qc:77
void ad_hogreham_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand5, 2);
	// void() ad_hogreham_stand5 =[ $stand5, ad_hogreham_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_hogreham_stand6);
	QCPP_CALL(572008, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogreham.qc:78
void ad_hogreham_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand6, 2);
	// void() ad_hogreham_stand6 =[ $stand6, ad_hogreham_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_hogreham_stand7);
	QCPP_CALL(572011, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogreham.qc:79
void ad_hogreham_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand7, 2);
	// void() ad_hogreham_stand7 =[ $stand7, ad_hogreham_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_hogreham_stand8);
	QCPP_CALL(572014, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogreham.qc:80
void ad_hogreham_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_stand8, 2);
	// void() ad_hogreham_stand8 =[ $stand8, ad_hogreham_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_hogreham_stand1);
	QCPP_CALL(572017, 0, qct::ad_ai_stand);
}

// ad/ad_mon_hogreham.qc:83
void ad_hogreham_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk1, 3);
	// void() ad_hogreham_walk1 =[ $walk1,  ad_hogreham_walk2 ] {ad_ai_walk(4);};
	QCPP_STATE(8.0f, G->ad_hogreham_walk2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572021, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:84
void ad_hogreham_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk2, 3);
	// void() ad_hogreham_walk2 =[ $walk2,  ad_hogreham_walk3 ] {ad_ai_walk(4);};
	QCPP_STATE(9.0f, G->ad_hogreham_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572025, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:85
void ad_hogreham_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk3, 2);
	// void() ad_hogreham_walk3 =[ $walk3,  ad_hogreham_walk4 ] {ad_monster_idle_sound(); ad_ai_walk(4);};
	QCPP_STATE(10.0f, G->ad_hogreham_walk4);
	QCPP_CALL(572028, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572030, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:86
void ad_hogreham_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk4, 3);
	// void() ad_hogreham_walk4 =[ $walk4,  ad_hogreham_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(11.0f, G->ad_hogreham_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572034, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:87
void ad_hogreham_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk5, 3);
	// void() ad_hogreham_walk5 =[ $walk5,  ad_hogreham_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(12.0f, G->ad_hogreham_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572038, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:88
void ad_hogreham_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk6, 3);
	// void() ad_hogreham_walk6 =[ $walk6,  ad_hogreham_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(13.0f, G->ad_hogreham_walk7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572042, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572044, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:89
void ad_hogreham_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk7, 3);
	// void() ad_hogreham_walk7 =[ $walk7,  ad_hogreham_walk8 ] {ad_ai_walk(4);};
	QCPP_STATE(14.0f, G->ad_hogreham_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572048, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:90
void ad_hogreham_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk8, 3);
	// void() ad_hogreham_walk8 =[ $walk8,  ad_hogreham_walk9 ] {ad_ai_walk(4);};
	QCPP_STATE(15.0f, G->ad_hogreham_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572052, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:91
void ad_hogreham_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk9, 3);
	// void() ad_hogreham_walk9 =[ $walk9,  ad_hogreham_walk10 ] {ad_ai_walk(4);};
	QCPP_STATE(16.0f, G->ad_hogreham_walk10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572056, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:92
void ad_hogreham_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk10, 3);
	// void() ad_hogreham_walk10 =[ $walk10, ad_hogreham_walk11 ] {ad_ai_walk(4);};
	QCPP_STATE(17.0f, G->ad_hogreham_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572060, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:93
void ad_hogreham_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk11, 3);
	// void() ad_hogreham_walk11 =[ $walk11, ad_hogreham_walk12 ] {ad_ai_walk(4);};
	QCPP_STATE(18.0f, G->ad_hogreham_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572064, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:94
void ad_hogreham_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_walk12, 3);
	// void() ad_hogreham_walk12 =[ $walk12, ad_hogreham_walk1 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(3);};
	QCPP_STATE(19.0f, G->ad_hogreham_walk1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572068, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572070, 1, qct::ad_ai_walk);
}

// ad/ad_mon_hogreham.qc:97
void ad_hogreham_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run1, 2);
	// void() ad_hogreham_run1 =[ $run1,  ad_hogreham_run2 ] {ad_monster_idle_sound(); ad_ai_run(8);};
	QCPP_STATE(20.0f, G->ad_hogreham_run2);
	QCPP_CALL(572073, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572075, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogreham.qc:98
void ad_hogreham_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run2, 3);
	// void() ad_hogreham_run2 =[ $run2,  ad_hogreham_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(13);};
	QCPP_STATE(21.0f, G->ad_hogreham_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572079, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(572081, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogreham.qc:99
void ad_hogreham_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run3, 3);
	// void() ad_hogreham_run3 =[ $run3,  ad_hogreham_run4 ] {ad_ai_run(13);};
	QCPP_STATE(22.0f, G->ad_hogreham_run4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(572085, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogreham.qc:100
void ad_hogreham_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run4, 3);
	// void() ad_hogreham_run4 =[ $run4,  ad_hogreham_run5 ] {ad_ai_run(13);};
	QCPP_STATE(23.0f, G->ad_hogreham_run5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(572089, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogreham.qc:101
void ad_hogreham_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run5, 3);
	// void() ad_hogreham_run5 =[ $run5,  ad_hogreham_run6 ] {ad_ai_run(8);};
	QCPP_STATE(24.0f, G->ad_hogreham_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572093, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogreham.qc:102
void ad_hogreham_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run6, 3);
	// void() ad_hogreham_run6 =[ $run6,  ad_hogreham_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(16);};
	QCPP_STATE(25.0f, G->ad_hogreham_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572097, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(572099, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogreham.qc:103
void ad_hogreham_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run7, 3);
	// void() ad_hogreham_run7 =[ $run7,  ad_hogreham_run8 ] {ad_ai_run(18);};
	QCPP_STATE(26.0f, G->ad_hogreham_run8);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(572103, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogreham.qc:104
void ad_hogreham_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_run8, 3);
	// void() ad_hogreham_run8 =[ $run8,  ad_hogreham_run1 ] {ad_ai_run(13);};
	QCPP_STATE(27.0f, G->ad_hogreham_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(572107, 1, qct::ad_ai_run);
}

// ad/ad_mon_hogreham.qc:109
void ad_hogreham_swing1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing1, 3);
	// void() ad_hogreham_swing1 =[ $swing1, ad_hogreham_swing2 ] {ad_ai_charge(4);};
	QCPP_STATE(28.0f, G->ad_hogreham_swing2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572111, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:110
void ad_hogreham_swing2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing2, 3);
	// void() ad_hogreham_swing2 =[ $swing2, ad_hogreham_swing3 ] {ad_ai_charge(8);ad_hogreham_sound(4);};
	QCPP_STATE(29.0f, G->ad_hogreham_swing3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572115, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572117, 1, qct::ad_hogreham_sound);
}

// ad/ad_mon_hogreham.qc:111
void ad_hogreham_swing3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing3, 3);
	// void() ad_hogreham_swing3 =[ $swing3, ad_hogreham_swing4 ] {ad_ai_charge(8);};
	QCPP_STATE(30.0f, G->ad_hogreham_swing4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572121, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:112
void ad_hogreham_swing4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing4, 3);
	// void() ad_hogreham_swing4 =[ $swing4, ad_hogreham_swing5 ] {ad_ai_charge(8);};
	QCPP_STATE(31.0f, G->ad_hogreham_swing5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572125, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:113
void ad_hogreham_swing5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing5, 3);
	// void() ad_hogreham_swing5 =[ $swing5, ad_hogreham_swing6 ] {ad_ai_charge(12);};
	QCPP_STATE(32.0f, G->ad_hogreham_swing6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(572129, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:114
void ad_hogreham_swing6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing6, 3);
	// void() ad_hogreham_swing6 =[ $swing6, ad_hogreham_swing7 ] {ad_ai_forward(14);
	QCPP_STATE(33.0f, G->ad_hogreham_swing7);
	qc::ad_ai_forward(14.0f);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	game::self ().set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash(20.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// };
}

// ad/ad_mon_hogreham.qc:118
void ad_hogreham_swing7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing7, 3);
	// void() ad_hogreham_swing7 =[ $swing7, ad_hogreham_swing8 ] {ad_ai_forward(7);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(34.0f, G->ad_hogreham_swing8);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(572145, 1, qct::ad_ai_forward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572147, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_hogreham.qc:119
void ad_hogreham_swing8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing8, 3);
	// void() ad_hogreham_swing8 =[ $swing8, ad_hogreham_swing9 ] {ad_ai_forward(3);};
	QCPP_STATE(35.0f, G->ad_hogreham_swing9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572151, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:120
void ad_hogreham_swing9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing9, 3);
	// void() ad_hogreham_swing9 =[ $swing9, ad_hogreham_swing10 ] {ad_ai_forward(3);};
	QCPP_STATE(36.0f, G->ad_hogreham_swing10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572155, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:121
void ad_hogreham_swing10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing10, 3);
	// void() ad_hogreham_swing10 =[ $swing10, ad_hogreham_swing11 ] {ad_ai_forward(3);};
	QCPP_STATE(37.0f, G->ad_hogreham_swing11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572159, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:122
void ad_hogreham_swing11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing11, 3);
	// void() ad_hogreham_swing11 =[ $swing11, ad_hogreham_swing12 ] {ad_ai_forward(3);};
	QCPP_STATE(38.0f, G->ad_hogreham_swing12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572163, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:123
void ad_hogreham_swing12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing12, 2);
	// void() ad_hogreham_swing12 =[ $swing12, ad_hogreham_swing13 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(39.0f, G->ad_hogreham_swing13);
	QCPP_CALL(572166, 0, qct::ad_ai_face);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572168, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_hogreham.qc:124
void ad_hogreham_swing13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing13, 2);
	// void() ad_hogreham_swing13 =[ $swing13, ad_hogreham_swing14 ] {ad_ai_face();};
	QCPP_STATE(40.0f, G->ad_hogreham_swing14);
	QCPP_CALL(572171, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:125
void ad_hogreham_swing14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_swing14, 2);
	// void() ad_hogreham_swing14 =[ $swing14, ad_hogreham_run1 ] {ad_ai_face();};
	QCPP_STATE(41.0f, G->ad_hogreham_run1);
	QCPP_CALL(572174, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:128
void ad_hogreham_smash1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash1, 3);
	// void() ad_hogreham_smash1 =[ $smash1, ad_hogreham_smash2 ] {ad_ai_charge(10);};
	QCPP_STATE(42.0f, G->ad_hogreham_smash2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(572178, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:129
void ad_hogreham_smash2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash2, 3);
	// void() ad_hogreham_smash2 =[ $smash2, ad_hogreham_smash3 ] {ad_ai_charge(10);ad_hogreham_sound(4);};
	QCPP_STATE(43.0f, G->ad_hogreham_smash3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(572182, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572184, 1, qct::ad_hogreham_sound);
}

// ad/ad_mon_hogreham.qc:130
void ad_hogreham_smash3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash3, 3);
	// void() ad_hogreham_smash3 =[ $smash3, ad_hogreham_smash4 ] {ad_ai_charge(10);};
	QCPP_STATE(44.0f, G->ad_hogreham_smash4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(572188, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:131
void ad_hogreham_smash4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash4, 3);
	// void() ad_hogreham_smash4 =[ $smash4, ad_hogreham_smash5 ] {ad_ai_charge(8);};
	QCPP_STATE(45.0f, G->ad_hogreham_smash5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572192, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:132
void ad_hogreham_smash5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash5, 3);
	// void() ad_hogreham_smash5 =[ $smash5, ad_hogreham_smash6 ] {ad_ai_charge(6);};
	QCPP_STATE(46.0f, G->ad_hogreham_smash6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(572196, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:133
void ad_hogreham_smash6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash6, 2);
	// void() ad_hogreham_smash6 =[ $smash6, ad_hogreham_smash7 ] {ad_ai_face();};
	QCPP_STATE(47.0f, G->ad_hogreham_smash7);
	QCPP_CALL(572199, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:134
void ad_hogreham_smash7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash7, 2);
	// void() ad_hogreham_smash7 =[ $smash7, ad_hogreham_smash8 ] {ad_ai_face();};
	QCPP_STATE(48.0f, G->ad_hogreham_smash8);
	QCPP_CALL(572202, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:135
void ad_hogreham_smash8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash8, 2);
	// void() ad_hogreham_smash8 =[ $smash8, ad_hogreham_smash9 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(49.0f, G->ad_hogreham_smash9);
	QCPP_CALL(572205, 0, qct::ad_ai_face);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572207, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_hogreham.qc:136
void ad_hogreham_smash9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash9, 2);
	// void() ad_hogreham_smash9 =[ $smash9, ad_hogreham_smash10 ] {ad_ai_face();};
	QCPP_STATE(50.0f, G->ad_hogreham_smash10);
	QCPP_CALL(572210, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:137
void ad_hogreham_smash10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash10, 2);
	glm::vec3 v0;
	// void() ad_hogreham_smash10 =[ $smash10, ad_hogreham_smash11 ] {ad_ai_face();
	QCPP_STATE(51.0f, G->ad_hogreham_smash11);
	qc::ad_ai_face();
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	game::self ().set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);self.ad_meleecontact = ad_FALSE;
	game::self ().set (&qfields::ad_meleecontact, G->TRUE_);
	qc::ad_ai_meleesmash(30.0f);
	game::self ().set (&qfields::ad_meleecontact, 0.0f);
	// makevectors (self.angles);    // Put impact infront of ogre
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.finalangle = self.origin + (v_forward * 56) + (-v_up * 22);
	v0 = E(G->self)->origin + (G->v_forward * 56.0f);
	game::self ().set (&qfields::finalangle, v0 + ((glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up) * 22.0f));
	// ad_particle_explode(self.finalangle, 24, 0.5, ad_PARTICLE_BURST_FIRE, ad_PARTICLE_BURST_SHOCKWAVE);
	qc::ad_particle_explode(E(G->self)->finalangle, 24.0f, 0.5f, G->FL_MONSTER_, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// sound (self, ad_CHAN_WEAPON, "ogre/ham_hit.wav", 1, ad_ATTN_IDLE);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(69224, "ogre/ham_hit.wav"), 1.0f, G->VR_ATT_DAGGER_);
	// };
}

// ad/ad_mon_hogreham.qc:145
void ad_hogreham_smash11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash11, 2);
	// void() ad_hogreham_smash11 =[ $smash11, ad_hogreham_smash12 ] {};
	QCPP_STATE(52.0f, G->ad_hogreham_smash12);
}

// ad/ad_mon_hogreham.qc:146
void ad_hogreham_smash12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash12, 2);
	// void() ad_hogreham_smash12 =[ $smash12, ad_hogreham_smash13 ] {};
	QCPP_STATE(53.0f, G->ad_hogreham_smash13);
}

// ad/ad_mon_hogreham.qc:147
void ad_hogreham_smash13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash13, 2);
	// void() ad_hogreham_smash13 =[ $smash13, ad_hogreham_smash14 ] {ad_ai_face();};
	QCPP_STATE(54.0f, G->ad_hogreham_smash14);
	QCPP_CALL(572250, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:148
void ad_hogreham_smash14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_smash14, 2);
	// void() ad_hogreham_smash14 =[ $smash14, ad_hogreham_run1 ] {ad_ai_face();};
	QCPP_STATE(55.0f, G->ad_hogreham_run1);
	QCPP_CALL(572253, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:157
void ad_hogreham_slam1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam1, 3);
	// void() ad_hogreham_slam1 =[ $slam1,  ad_hogreham_slam2 ] {ad_ai_charge(2);};
	QCPP_STATE(56.0f, G->ad_hogreham_slam2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572257, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:158
void ad_hogreham_slam2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam2, 3);
	// void() ad_hogreham_slam2 =[ $slam2,  ad_hogreham_slam3 ] {ad_ai_charge(2);};
	QCPP_STATE(57.0f, G->ad_hogreham_slam3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572261, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:159
void ad_hogreham_slam3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam3, 3);
	// void() ad_hogreham_slam3 =[ $slam3,  ad_hogreham_slam4 ] {ad_ai_charge(2);};
	QCPP_STATE(58.0f, G->ad_hogreham_slam4);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572265, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:160
void ad_hogreham_slam4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam4, 3);
	// void() ad_hogreham_slam4 =[ $slam4,  ad_hogreham_slam5 ] {ad_ai_charge(2);};
	QCPP_STATE(59.0f, G->ad_hogreham_slam5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572269, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:161
void ad_hogreham_slam5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam5, 3);
	// void() ad_hogreham_slam5 =[ $slam5,  ad_hogreham_slam6 ] {ad_ai_charge(3);};
	QCPP_STATE(60.0f, G->ad_hogreham_slam6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572273, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:162
void ad_hogreham_slam6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam6, 3);
	// void() ad_hogreham_slam6 =[ $slam6,  ad_hogreham_slam7 ] {ad_ai_charge(3);};
	QCPP_STATE(61.0f, G->ad_hogreham_slam7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572277, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:163
void ad_hogreham_slam7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam7, 2);
	// void() ad_hogreham_slam7 =[ $slam7,  ad_hogreham_slam8 ] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_hogreham_slam8);
	QCPP_CALL(572280, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:164
void ad_hogreham_slam8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam8, 2);
	// void() ad_hogreham_slam8 =[ $slam8,  ad_hogreham_slam9 ] {ad_ai_face();};
	QCPP_STATE(63.0f, G->ad_hogreham_slam9);
	QCPP_CALL(572283, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:165
void ad_hogreham_slam9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam9, 3);
	const Ent self = game::self ();
	bool t0;
	// void() ad_hogreham_slam9 =[ $slam9,  ad_hogreham_slam10 ] {ad_ai_charge(6);
	QCPP_STATE(64.0f, G->ad_hogreham_slam10);
	qc::ad_ai_charge(6.0f);
	// if (random() < 0.2) sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_IDLE);
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_sight_sound.bits ()), 1.0f, G->VR_ATT_DAGGER_);
		// };
		return;
	}
	// else ad_hogreham_sound(4);
	qc::ad_hogreham_sound(4.0f);
	// };
}

// ad/ad_mon_hogreham.qc:170
void ad_hogreham_slam10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam10, 3);
	// void() ad_hogreham_slam10 =[ $slam10, ad_hogreham_slam11 ] {ad_ai_charge(8);};
	QCPP_STATE(65.0f, G->ad_hogreham_slam11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572303, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:171
void ad_hogreham_slam11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam11, 3);
	// void() ad_hogreham_slam11 =[ $slam11, ad_hogreham_slam12 ] {ad_ai_charge(8);};
	QCPP_STATE(66.0f, G->ad_hogreham_slam12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572307, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:172
void ad_hogreham_slam12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam12, 3);
	// void() ad_hogreham_slam12 =[ $slam12, ad_hogreham_slam13 ] {ad_ai_charge(4);};
	QCPP_STATE(67.0f, G->ad_hogreham_slam13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572311, 1, qct::ad_ai_charge);
}

// ad/ad_mon_hogreham.qc:173
void ad_hogreham_slam13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam13, 3);
	// void() ad_hogreham_slam13 =[ $slam13, ad_hogreham_slam14 ] {
	QCPP_STATE(68.0f, G->ad_hogreham_slam14);
	// ad_ai_chargenoturn(4); self.ad_meleehitsound = "ogre/ham_wave.wav";
	qc::ad_ai_chargenoturn(4.0f);
	game::self ().set (&qfields::ad_meleehitsound, game::Str (QSTR(69225, "ogre/ham_wave.wav")));
	// ad_ai_shockwave(ad_MONAI_HAMMERIMPACT, ad_MONAI_HAMMERDAMAGE, ad_MONAI_HAMMERRADIUS, ad_MONAI_HAMMERFORWARD, ad_MONAI_HAMMERUP);
	qc::ad_ai_shockwave(G->ad_MONAI_HAMMERIMPACT, G->IID_LAVA_NAILGUN_, G->FL_ONGROUND_, G->VR_GRENSHOT_KNOCK_MIN_, G->VR_SHOVE_FRICTION_);
	// };
}

// ad/ad_mon_hogreham.qc:177
void ad_hogreham_slam14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam14, 3);
	// void() ad_hogreham_slam14 =[ $slam14, ad_hogreham_slam15 ] {ad_ai_chargenoturn(3);};
	QCPP_STATE(69.0f, G->ad_hogreham_slam15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572327, 1, qct::ad_ai_chargenoturn);
}

// ad/ad_mon_hogreham.qc:178
void ad_hogreham_slam15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam15, 2);
	// void() ad_hogreham_slam15 =[ $slam15, ad_hogreham_slam16 ] {};
	QCPP_STATE(70.0f, G->ad_hogreham_slam16);
}

// ad/ad_mon_hogreham.qc:179
void ad_hogreham_slam16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam16, 2);
	// void() ad_hogreham_slam16 =[ $slam16, ad_hogreham_slam17 ] {};
	QCPP_STATE(71.0f, G->ad_hogreham_slam17);
}

// ad/ad_mon_hogreham.qc:180
void ad_hogreham_slam17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_slam17, 5);
	const Ent self = game::self ();
	int t0;
	// void() ad_hogreham_slam17 =[ $slam17, ad_hogreham_run1 ] {
	QCPP_STATE(72.0f, G->ad_hogreham_run1);
	// if (self.enemy.health > 1) {
	if (E(self->enemy)->health > 1.0f)
	{
		// if (ad_visxray(self.enemy, self.view_ofs, self.enemy.view_ofs, ad_FALSE)) {
		t0 = QI(qc::ad_visxray(QI(self->enemy.bits ()), self->view_ofs, E(self->enemy)->view_ofs, G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			// self.ad_attack_state = ad_AS_MISSILE;
			self.set (&qfields::ad_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.think = self.ad_th_missile;
			self.set (&qfields::think, self->ad_th_missile);
		}
		// };
	}
}

// ad/ad_mon_hogreham.qc:193
void ad_hogreham_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_melee, 7);
	const Ent self = game::self ();
	// self.ad_pain_finished = time + 2;
	self.set (&qfields::ad_pain_finished, G->time + 2.0f);
	// if (self.spawnflags & ad_MON_HOGRE_METAL) ad_hogreham_slam1();
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_hogreham_slam1();
		// };
		return;
	}
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	self.set (&qfields::lip, F(OFS_RETURN));
	// if (self.lip < 0.5) ad_hogreham_smash1();
	if (self->lip < 0.5f)
	{
		qc::ad_hogreham_smash1();
		// };
		return;
	}
	// else ad_hogreham_swing1();
	qc::ad_hogreham_swing1();
	// };
}

// ad/ad_mon_hogreham.qc:207
void ad_hogreham_shoot1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot1, 2);
	const Ent self = game::self ();
	// void() ad_hogreham_shoot1 =[ $shoot1,  ad_hogreham_shoot2 ] {ad_ai_face();
	QCPP_STATE(81.0f, G->ad_hogreham_shoot2);
	qc::ad_ai_face();
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound();
	F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed();
	self.set (&qfields::ad_attack_speed, F(OFS_RETURN));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_hogreham.qc:210
void ad_hogreham_shoot2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot2, 2);
	const Ent self = game::self ();
	// void() ad_hogreham_shoot2 =[ $shoot2,  ad_hogreham_shoot3 ] {ad_ai_face();
	QCPP_STATE(82.0f, G->ad_hogreham_shoot3);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_hogreham.qc:212
void ad_hogreham_shoot3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot3, 2);
	const Ent self = game::self ();
	// void() ad_hogreham_shoot3 =[ $shoot3,  ad_hogreham_shoot4 ] {ad_ai_face();
	QCPP_STATE(83.0f, G->ad_hogreham_shoot4);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_hogreham.qc:214
void ad_hogreham_shoot4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot4, 2);
	const Ent self = game::self ();
	// void() ad_hogreham_shoot4 =[ $shoot4,  ad_hogreham_shoot5 ] {ad_ai_face();
	QCPP_STATE(84.0f, G->ad_hogreham_shoot5);
	qc::ad_ai_face();
	// ad_MonsterFireGrenade(self.origin, self.enemy.origin);};
	qc::ad_MonsterFireGrenade(self->origin, E(self->enemy)->origin);
}

// ad/ad_mon_hogreham.qc:216
void ad_hogreham_shoot5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot5, 2);
	// void() ad_hogreham_shoot5 =[ $shoot5,  ad_hogreham_shoot6 ] {ad_ai_face();};
	QCPP_STATE(85.0f, G->ad_hogreham_shoot6);
	QCPP_CALL(572416, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:217
void ad_hogreham_shoot6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot6, 2);
	// void() ad_hogreham_shoot6 =[ $shoot6,  ad_hogreham_shoot7 ] {ad_ai_face();};
	QCPP_STATE(86.0f, G->ad_hogreham_shoot7);
	QCPP_CALL(572419, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:218
void ad_hogreham_shoot7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_shoot7, 2);
	// void() ad_hogreham_shoot7 =[ $shoot7,  ad_hogreham_run1 ] {ad_ai_face();};
	QCPP_STATE(87.0f, G->ad_hogreham_run1);
	QCPP_CALL(572422, 0, qct::ad_ai_face);
}

// ad/ad_mon_hogreham.qc:223
void ad_hogreham_painA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painA1, 2);
	// void() ad_hogreham_painA1 =[ $painA1, ad_hogreham_painA2 ] {};
	QCPP_STATE(94.0f, G->ad_hogreham_painA2);
}

// ad/ad_mon_hogreham.qc:224
void ad_hogreham_painA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painA2, 2);
	// void() ad_hogreham_painA2 =[ $painA2, ad_hogreham_painA3 ] {};
	QCPP_STATE(95.0f, G->ad_hogreham_painA3);
}

// ad/ad_mon_hogreham.qc:225
void ad_hogreham_painA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painA3, 2);
	// void() ad_hogreham_painA3 =[ $painA3, ad_hogreham_painA4 ] {};
	QCPP_STATE(96.0f, G->ad_hogreham_painA4);
}

// ad/ad_mon_hogreham.qc:226
void ad_hogreham_painA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painA4, 2);
	// void() ad_hogreham_painA4 =[ $painA4, ad_hogreham_painA5 ] {};
	QCPP_STATE(97.0f, G->ad_hogreham_painA5);
}

// ad/ad_mon_hogreham.qc:227
void ad_hogreham_painA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painA5, 2);
	// void() ad_hogreham_painA5 =[ $painA5, ad_hogreham_run1 ] {};
	QCPP_STATE(98.0f, G->ad_hogreham_run1);
}

// ad/ad_mon_hogreham.qc:232
void ad_hogreham_painB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB1, 3);
	// void() ad_hogreham_painB1 =[ $painB1, ad_hogreham_painB2 ] {ad_ai_pain(7);};
	QCPP_STATE(99.0f, G->ad_hogreham_painB2);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(572436, 1, qct::ad_ai_pain);
}

// ad/ad_mon_hogreham.qc:233
void ad_hogreham_painB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB2, 3);
	// void() ad_hogreham_painB2 =[ $painB2, ad_hogreham_painB3 ] {ad_ai_pain(5);};
	QCPP_STATE(100.0f, G->ad_hogreham_painB3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(572440, 1, qct::ad_ai_pain);
}

// ad/ad_mon_hogreham.qc:234
void ad_hogreham_painB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB3, 2);
	// void() ad_hogreham_painB3 =[ $painB3, ad_hogreham_painB4 ] {};
	QCPP_STATE(101.0f, G->ad_hogreham_painB4);
}

// ad/ad_mon_hogreham.qc:235
void ad_hogreham_painB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB4, 3);
	// void() ad_hogreham_painB4 =[ $painB4, ad_hogreham_painB5 ] {ad_monster_footstep(ad_FALSE); };
	QCPP_STATE(102.0f, G->ad_hogreham_painB5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572446, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_hogreham.qc:236
void ad_hogreham_painB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB5, 2);
	// void() ad_hogreham_painB5 =[ $painB5, ad_hogreham_painB6 ] {};
	QCPP_STATE(103.0f, G->ad_hogreham_painB6);
}

// ad/ad_mon_hogreham.qc:237
void ad_hogreham_painB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB6, 3);
	// void() ad_hogreham_painB6 =[ $painB6, ad_hogreham_painB7 ] {ad_ai_forward(2);};
	QCPP_STATE(104.0f, G->ad_hogreham_painB7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572452, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:238
void ad_hogreham_painB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB7, 3);
	// void() ad_hogreham_painB7 =[ $painB7, ad_hogreham_painB8 ] {ad_ai_forward(2);};
	QCPP_STATE(105.0f, G->ad_hogreham_painB8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572456, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:239
void ad_hogreham_painB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB8, 3);
	// void() ad_hogreham_painB8 =[ $painB8, ad_hogreham_painB9 ] {ad_ai_forward(2);};
	QCPP_STATE(106.0f, G->ad_hogreham_painB9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572460, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:240
void ad_hogreham_painB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB9, 3);
	// void() ad_hogreham_painB9 =[ $painB9, ad_hogreham_painB10] {ad_ai_forward(2);};
	QCPP_STATE(107.0f, G->ad_hogreham_painB10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572464, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:241
void ad_hogreham_painB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB10, 3);
	// void() ad_hogreham_painB10=[ $painB10, ad_hogreham_painB11] {ad_ai_forward(2);};
	QCPP_STATE(108.0f, G->ad_hogreham_painB11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572468, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:242
void ad_hogreham_painB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB11, 3);
	// void() ad_hogreham_painB11=[ $painB11, ad_hogreham_painB12] {ad_ai_forward(2);};
	QCPP_STATE(109.0f, G->ad_hogreham_painB12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572472, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:243
void ad_hogreham_painB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB12, 3);
	// void() ad_hogreham_painB12=[ $painB12, ad_hogreham_painB13] {ad_ai_forward(2);};
	QCPP_STATE(110.0f, G->ad_hogreham_painB13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572476, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:244
void ad_hogreham_painB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painB13, 3);
	// void() ad_hogreham_painB13=[ $painB13, ad_hogreham_run1 ] {ad_monster_footstep(ad_FALSE); ad_ai_forward(2);};
	QCPP_STATE(111.0f, G->ad_hogreham_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572480, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572482, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:249
void ad_hogreham_painC1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC1, 3);
	// void() ad_hogreham_painC1 =[ $painC1, ad_hogreham_painC2 ] {ad_ai_pain(5);};
	QCPP_STATE(112.0f, G->ad_hogreham_painC2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(572486, 1, qct::ad_ai_pain);
}

// ad/ad_mon_hogreham.qc:250
void ad_hogreham_painC2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC2, 3);
	// void() ad_hogreham_painC2 =[ $painC2, ad_hogreham_painC3 ] {ad_ai_pain(2);};
	QCPP_STATE(113.0f, G->ad_hogreham_painC3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572490, 1, qct::ad_ai_pain);
}

// ad/ad_mon_hogreham.qc:251
void ad_hogreham_painC3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC3, 2);
	// void() ad_hogreham_painC3 =[ $painC3, ad_hogreham_painC4 ] {};
	QCPP_STATE(114.0f, G->ad_hogreham_painC4);
}

// ad/ad_mon_hogreham.qc:252
void ad_hogreham_painC4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC4, 2);
	// void() ad_hogreham_painC4 =[ $painC4, ad_hogreham_painC5 ] {};
	QCPP_STATE(115.0f, G->ad_hogreham_painC5);
}

// ad/ad_mon_hogreham.qc:253
void ad_hogreham_painC5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC5, 3);
	// void() ad_hogreham_painC5 =[ $painC5, ad_hogreham_painC6 ] {ad_hogreham_sound(3);}; // Ogre hits floor
	QCPP_STATE(116.0f, G->ad_hogreham_painC6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572498, 1, qct::ad_hogreham_sound);
}

// ad/ad_mon_hogreham.qc:254
void ad_hogreham_painC6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC6, 2);
	// void() ad_hogreham_painC6 =[ $painC6, ad_hogreham_painC7 ] {};
	QCPP_STATE(117.0f, G->ad_hogreham_painC7);
}

// ad/ad_mon_hogreham.qc:255
void ad_hogreham_painC7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC7, 2);
	// void() ad_hogreham_painC7 =[ $painC7, ad_hogreham_painC8 ] {};
	QCPP_STATE(118.0f, G->ad_hogreham_painC8);
}

// ad/ad_mon_hogreham.qc:256
void ad_hogreham_painC8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC8, 2);
	// void() ad_hogreham_painC8 =[ $painC8, ad_hogreham_painC9 ] {};
	QCPP_STATE(119.0f, G->ad_hogreham_painC9);
}

// ad/ad_mon_hogreham.qc:257
void ad_hogreham_painC9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC9, 2);
	// void() ad_hogreham_painC9 =[ $painC9, ad_hogreham_painC10 ] {};
	QCPP_STATE(120.0f, G->ad_hogreham_painC10);
}

// ad/ad_mon_hogreham.qc:258
void ad_hogreham_painC10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC10, 3);
	// void() ad_hogreham_painC10=[ $painC10, ad_hogreham_painC11 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(121.0f, G->ad_hogreham_painC11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572510, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_hogreham.qc:259
void ad_hogreham_painC11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC11, 2);
	// void() ad_hogreham_painC11=[ $painC11, ad_hogreham_painC12 ] {};
	QCPP_STATE(122.0f, G->ad_hogreham_painC12);
}

// ad/ad_mon_hogreham.qc:260
void ad_hogreham_painC12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC12, 2);
	// void() ad_hogreham_painC12=[ $painC12, ad_hogreham_painC13 ] {};
	QCPP_STATE(123.0f, G->ad_hogreham_painC13);
}

// ad/ad_mon_hogreham.qc:261
void ad_hogreham_painC13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC13, 3);
	// void() ad_hogreham_painC13=[ $painC13, ad_hogreham_painC14 ] {ad_monster_footstep(ad_FALSE);ad_ai_forward(3);};
	QCPP_STATE(124.0f, G->ad_hogreham_painC14);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572518, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572520, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:262
void ad_hogreham_painC14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC14, 3);
	// void() ad_hogreham_painC14=[ $painC14, ad_hogreham_painC15 ] {ad_ai_forward(4);};
	QCPP_STATE(125.0f, G->ad_hogreham_painC15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572524, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:263
void ad_hogreham_painC15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC15, 3);
	// void() ad_hogreham_painC15=[ $painC15, ad_hogreham_painC16 ] {ad_ai_forward(4);};
	QCPP_STATE(126.0f, G->ad_hogreham_painC16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572528, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:264
void ad_hogreham_painC16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC16, 3);
	// void() ad_hogreham_painC16=[ $painC16, ad_hogreham_painC17 ] {ad_ai_forward(5);};
	QCPP_STATE(127.0f, G->ad_hogreham_painC17);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(572532, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:265
void ad_hogreham_painC17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_painC17, 3);
	// void() ad_hogreham_painC17=[ $painC17, ad_hogreham_run1 ] {ad_ai_forward(4);};
	QCPP_STATE(128.0f, G->ad_hogreham_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572536, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:269
void ad_hogreham_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_pain, 3);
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
			// if (self.lip < 0.65) ad_hogreham_painA1 ();
			if (self->lip < 0.649999976f)
			{
				qc::ad_hogreham_painA1();
				// else if (self.lip < 0.85) {
			}
			else if (self->lip < 0.850000024f)
			{
				// self.ad_pain_finished = time + 2;
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogreham_painB1 ();
				qc::ad_hogreham_painB1();
				// else {
				// self.ad_pain_finished = time + 2;
			}
			else
			{
				self.set (&qfields::ad_pain_finished, G->time + 2.0f);
				// ad_hogreham_painC1 ();
				qc::ad_hogreham_painC1();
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

// ad/ad_mon_hogreham.qc:308
void ad_hogreham_dieA1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA1, 3);
	// void() ad_hogreham_dieA1 =[ $deathA1, ad_hogreham_dieA2 ] {ad_ai_forward(14);};
	QCPP_STATE(137.0f, G->ad_hogreham_dieA2);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(572593, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:309
void ad_hogreham_dieA2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA2, 2);
	// void() ad_hogreham_dieA2 =[ $deathA2, ad_hogreham_dieA3 ] {ad_monster_check_gib();ad_ai_forward(14);};
	QCPP_STATE(138.0f, G->ad_hogreham_dieA3);
	QCPP_CALL(572596, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(572598, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:310
void ad_hogreham_dieA3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA3, 2);
	// void() ad_hogreham_dieA3 =[ $deathA3, ad_hogreham_dieA4 ] {ad_monster_check_gib();ad_ai_forward(3);
	QCPP_STATE(139.0f, G->ad_hogreham_dieA4);
	qc::ad_monster_check_gib();
	qc::ad_ai_forward(3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
}

// ad/ad_mon_hogreham.qc:312
void ad_hogreham_dieA4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA4, 3);
	// void() ad_hogreham_dieA4 =[ $deathA4, ad_hogreham_dieA5 ] {ad_ai_forward(1);};
	QCPP_STATE(140.0f, G->ad_hogreham_dieA5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(572612, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:313
void ad_hogreham_dieA5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA5, 3);
	// void() ad_hogreham_dieA5 =[ $deathA5, ad_hogreham_dieA6 ] {ad_ai_forward(1);};
	QCPP_STATE(141.0f, G->ad_hogreham_dieA6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(572616, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:314
void ad_hogreham_dieA6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA6, 3);
	// void() ad_hogreham_dieA6 =[ $deathA6, ad_hogreham_dieA7 ] {ad_ai_forward(1);};
	QCPP_STATE(142.0f, G->ad_hogreham_dieA7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(572620, 1, qct::ad_ai_forward);
}

// ad/ad_mon_hogreham.qc:315
void ad_hogreham_dieA7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA7, 3);
	// void() ad_hogreham_dieA7 =[ $deathA7, ad_hogreham_dieA8 ] {ad_hogreham_sound(3);}; // Hammer hits floor
	QCPP_STATE(143.0f, G->ad_hogreham_dieA8);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572624, 1, qct::ad_hogreham_sound);
}

// ad/ad_mon_hogreham.qc:316
void ad_hogreham_dieA8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA8, 2);
	// void() ad_hogreham_dieA8 =[ $deathA8, ad_hogreham_dieA9 ] {};
	QCPP_STATE(144.0f, G->ad_hogreham_dieA9);
}

// ad/ad_mon_hogreham.qc:317
void ad_hogreham_dieA9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA9, 2);
	// void() ad_hogreham_dieA9 =[ $deathA9, ad_hogreham_dieA10 ] {ad_monster_death_postcheck();};
	QCPP_STATE(145.0f, G->ad_hogreham_dieA10);
	QCPP_CALL(572629, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_hogreham.qc:318
void ad_hogreham_dieA10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieA10, 2);
	// void() ad_hogreham_dieA10 =[ $deathA10, ad_hogreham_dieA10 ] {ad_monster_deadbody_check();};
	QCPP_STATE(146.0f, G->ad_hogreham_dieA10);
	QCPP_CALL(572632, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_hogreham.qc:321
void ad_hogreham_dieB1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB1, 3);
	// void() ad_hogreham_dieB1 =[ $deathB1, ad_hogreham_dieB2 ] {ad_ai_back(4);};
	QCPP_STATE(147.0f, G->ad_hogreham_dieB2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572636, 1, qct::ad_ai_back);
}

// ad/ad_mon_hogreham.qc:322
void ad_hogreham_dieB2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB2, 2);
	// void() ad_hogreham_dieB2 =[ $deathB2, ad_hogreham_dieB3 ] {ad_monster_check_gib();ad_ai_back(10);};
	QCPP_STATE(148.0f, G->ad_hogreham_dieB3);
	QCPP_CALL(572639, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(572641, 1, qct::ad_ai_back);
}

// ad/ad_mon_hogreham.qc:323
void ad_hogreham_dieB3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB3, 2);
	// void() ad_hogreham_dieB3 =[ $deathB3, ad_hogreham_dieB4 ] {ad_monster_check_gib();ad_ai_back(3);};
	QCPP_STATE(149.0f, G->ad_hogreham_dieB4);
	QCPP_CALL(572644, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572646, 1, qct::ad_ai_back);
}

// ad/ad_mon_hogreham.qc:324
void ad_hogreham_dieB4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB4, 3);
	const Ent self = game::self ();
	// void() ad_hogreham_dieB4 =[ $deathB4, ad_hogreham_dieB5 ] {ad_ai_back(1);
	QCPP_STATE(150.0f, G->ad_hogreham_dieB5);
	qc::ad_ai_back(1.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	self.set (&qfields::solid, 0.0f);
	if (!QI(self->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
}

// ad/ad_mon_hogreham.qc:326
void ad_hogreham_dieB5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB5, 2);
	// void() ad_hogreham_dieB5 =[ $deathB5, ad_hogreham_dieB6 ] {};
	QCPP_STATE(151.0f, G->ad_hogreham_dieB6);
}

// ad/ad_mon_hogreham.qc:327
void ad_hogreham_dieB6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB6, 2);
	// void() ad_hogreham_dieB6 =[ $deathB6, ad_hogreham_dieB7 ] {};
	QCPP_STATE(152.0f, G->ad_hogreham_dieB7);
}

// ad/ad_mon_hogreham.qc:328
void ad_hogreham_dieB7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB7, 3);
	// void() ad_hogreham_dieB7 =[ $deathB7, ad_hogreham_dieB8 ] {ad_ai_back(1);};
	QCPP_STATE(153.0f, G->ad_hogreham_dieB8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(572663, 1, qct::ad_ai_back);
}

// ad/ad_mon_hogreham.qc:329
void ad_hogreham_dieB8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB8, 3);
	// void() ad_hogreham_dieB8 =[ $deathB8, ad_hogreham_dieB9 ] {ad_ai_back(1);};
	QCPP_STATE(154.0f, G->ad_hogreham_dieB9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(572667, 1, qct::ad_ai_back);
}

// ad/ad_mon_hogreham.qc:330
void ad_hogreham_dieB9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB9, 3);
	// void() ad_hogreham_dieB9 =[ $deathB9, ad_hogreham_dieB10 ] {ad_hogreham_sound(3);}; // Hammer hits floor
	QCPP_STATE(155.0f, G->ad_hogreham_dieB10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572671, 1, qct::ad_hogreham_sound);
}

// ad/ad_mon_hogreham.qc:331
void ad_hogreham_dieB10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB10, 2);
	// void() ad_hogreham_dieB10 =[ $deathB10, ad_hogreham_dieB11 ] {};
	QCPP_STATE(156.0f, G->ad_hogreham_dieB11);
}

// ad/ad_mon_hogreham.qc:332
void ad_hogreham_dieB11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB11, 2);
	// void() ad_hogreham_dieB11 =[ $deathB11, ad_hogreham_dieB12 ] {};
	QCPP_STATE(157.0f, G->ad_hogreham_dieB12);
}

// ad/ad_mon_hogreham.qc:333
void ad_hogreham_dieB12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB12, 2);
	// void() ad_hogreham_dieB12 =[ $deathB12, ad_hogreham_dieB13 ] {};
	QCPP_STATE(158.0f, G->ad_hogreham_dieB13);
}

// ad/ad_mon_hogreham.qc:334
void ad_hogreham_dieB13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB13, 2);
	// void() ad_hogreham_dieB13 =[ $deathB13, ad_hogreham_dieB14 ] {ad_monster_death_postcheck();};
	QCPP_STATE(159.0f, G->ad_hogreham_dieB14);
	QCPP_CALL(572680, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_hogreham.qc:335
void ad_hogreham_dieB14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_dieB14, 2);
	// void() ad_hogreham_dieB14 =[ $deathB14, ad_hogreham_dieB14 ] {ad_monster_deadbody_check();};
	QCPP_STATE(160.0f, G->ad_hogreham_dieB14);
	QCPP_CALL(572683, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_hogreham.qc:338
void ad_hogreham_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_die, 1);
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
		// if (self.lip < 0.5) ad_hogreham_dieA1();
		if (E(G->self)->lip < 0.5f)
		{
			qc::ad_hogreham_dieA1();
			// };
			return;
		}
		// else ad_hogreham_dieB1();
		qc::ad_hogreham_dieB1();
	}
	// };
}

// ad/ad_mon_hogreham.qc:352
void ad_hogreham_sound (float ad_soundtype)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_sound, 2);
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
	// else if (ad_soundtype == 4) sound (self, ad_CHAN_VOICE, "ogre/ham_swipe.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 4.0f)
	{
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(69226, "ogre/ham_swipe.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
}

// ad/ad_mon_hogreham.qc:364
void ad_hogreham_wakeup1a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup1a, 2);
	// void() ad_hogreham_wakeup1a =[ $smash7,  ad_hogreham_wakeup2a ] {ad_monster_sightsound();};
	QCPP_STATE(48.0f, G->ad_hogreham_wakeup2a);
	QCPP_CALL(572741, 0, qct::ad_monster_sightsound);
}

// ad/ad_mon_hogreham.qc:365
void ad_hogreham_wakeup2a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup2a, 2);
	// void() ad_hogreham_wakeup2a =[ $smash6,  ad_hogreham_wakeup3a ] {};
	QCPP_STATE(47.0f, G->ad_hogreham_wakeup3a);
}

// ad/ad_mon_hogreham.qc:366
void ad_hogreham_wakeup3a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup3a, 2);
	// void() ad_hogreham_wakeup3a =[ $smash8,  ad_hogreham_wakeup4a ] {};
	QCPP_STATE(49.0f, G->ad_hogreham_wakeup4a);
}

// ad/ad_mon_hogreham.qc:367
void ad_hogreham_wakeup4a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup4a, 2);
	// void() ad_hogreham_wakeup4a =[ $smash9,  ad_hogreham_wakeup5a ] {};
	QCPP_STATE(50.0f, G->ad_hogreham_wakeup5a);
}

// ad/ad_mon_hogreham.qc:368
void ad_hogreham_wakeup5a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup5a, 2);
	// void() ad_hogreham_wakeup5a =[ $smash10,  ad_hogreham_wakeup6a ] {};
	QCPP_STATE(51.0f, G->ad_hogreham_wakeup6a);
}

// ad/ad_mon_hogreham.qc:369
void ad_hogreham_wakeup6a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup6a, 2);
	// void() ad_hogreham_wakeup6a =[ $smash11,  ad_hogreham_wakeup7a ] {};
	QCPP_STATE(52.0f, G->ad_hogreham_wakeup7a);
}

// ad/ad_mon_hogreham.qc:370
void ad_hogreham_wakeup7a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup7a, 2);
	// void() ad_hogreham_wakeup7a =[ $smash12,  ad_hogreham_wakeup8a ] {};
	QCPP_STATE(53.0f, G->ad_hogreham_wakeup8a);
}

// ad/ad_mon_hogreham.qc:371
void ad_hogreham_wakeup8a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup8a, 2);
	// void() ad_hogreham_wakeup8a =[ $smash13,  ad_hogreham_wakeup9a ] {};
	QCPP_STATE(54.0f, G->ad_hogreham_wakeup9a);
}

// ad/ad_mon_hogreham.qc:372
void ad_hogreham_wakeup9a ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_hogreham_wakeup9a, 2);
	// void() ad_hogreham_wakeup9a =[ $smash14,  ad_hogreham_run1 ] {};
	QCPP_STATE(55.0f, G->ad_hogreham_run1);
}

// ad/ad_mon_hogreham.qc:385
void ad_monster_hogreham ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_hogreham, 1);
	const Ent self = game::self ();
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.mdl = "progs/mon_hogreham.mdl";  // New Ogre Model
	self.set (&qfields::mdl, game::Str (QSTR(69227, "progs/mon_hogreham.mdl")));
	// self.ad_headmdl = "progs/h_hogreham.mdl";  // Large head
	self.set (&qfields::ad_headmdl, game::Str (QSTR(69228, "progs/h_hogreham.mdl")));
	// self.ad_gib1mdl = "progs/w_ogreham.mdl";  // Ogre Hammer (3 skins)
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(69229, "progs/w_ogreham.mdl")));
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl";  // Left foot
	self.set (&qfields::ad_gib2mdl, game::Str (QSTR(68742, "progs/gib_ogfoot1.mdl")));
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl";  // Right foot
	self.set (&qfields::ad_gib3mdl, game::Str (QSTR(68743, "progs/gib_ogfoot2.mdl")));
	// self.ad_gib4mdl = "progs/w_ogregl.mdl";  // Grenade Launcher
	self.set (&qfields::ad_gib4mdl, game::Str (QSTR(68744, "progs/w_ogregl.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (ad_MODEL_PROJ_GRENADE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADE);
	// precache_model (ad_MODEL_PROJ_RINGSHOCK);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_RINGSHOCK);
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
	// precache_sound ("ogre/ham_swipe.wav"); // hammer swipe
	QBUILTIN(qb::precache_sound, QSTR(69226, "ogre/ham_swipe.wav"));
	// precache_sound ("ogre/ham_hit.wav"); // hammer hit ground
	QBUILTIN(qb::precache_sound, QSTR(69224, "ogre/ham_hit.wav"));
	// precache_sound ("ogre/ham_wave.wav"); // hammer shockwave
	QBUILTIN(qb::precache_sound, QSTR(69225, "ogre/ham_wave.wav"));
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	self.set (&qfields::ad_meleehitsound, game::Str (G->ad_GIB_SOUND_HEAVY));
	// precache_sound (self.ad_meleehitsound); // hammer hit
	QBUILTIN(qb::precache_sound, self->ad_meleehitsound.bits ());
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
	// if (self.health < 1) self.health = 300;
	if (self->health < 1.0f)
	{
		self.set (&qfields::health, 300.0f);
	}
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)self->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_HOGRE_METUPG;
		self.set (&qfields::health, self->health + G->MG3_BASE_HEALTH_);
		// self.ad_gib1skin = 1;
		self.set (&qfields::ad_gib1skin, 1.0f);
		// self.skin = 1;
		self.set (&qfields::skin, 1.0f);
		// else {
		// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	}
	else
	{
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			self.set (&qfields::ad_gib1mdl, self->ad_gib4mdl);
		}
		// self.ad_gib4mdl = "";
	}
	self.set (&qfields::ad_gib4mdl, game::Str (QSTR(53425, "")));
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
	// self.ad_gibhealth = -80;
	self.set (&qfields::ad_gibhealth, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 100;
	self.set (&qfields::ad_pain_flinch, 100.0f);
	// self.ad_pain_timeout = 2;  // High pain resistance
	self.set (&qfields::ad_pain_timeout, 2.0f);
	// self.ad_pain_longanim = ad_FALSE;
	self.set (&qfields::ad_pain_longanim, 0.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	self.set (&qfields::ad_attack_explosive, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;    // Smash contact
	self.set (&qfields::ad_meleecontact, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEBLUNTOGRE; // Hammer range
	self.set (&qfields::ad_meleerange, G->TOOCLOSE_CHARMER_DISTANCE_);
	// self.ad_movespeed = 0;      // Cannot be turret
	self.set (&qfields::ad_movespeed, 0.0f);
	// self.ad_deathstring = " was pulverized by a Hammer Ogre\n";
	self.set (&qfields::ad_deathstring, game::Str (QSTR(69230, " was pulverized by a Hammer Ogre\n")));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// self.ad_th_checkattack = ad_OgreHamCheckAttack;
	self.set (&qfields::ad_th_checkattack, G->ad_OgreHamCheckAttack);
	// self.ad_th_stand = ad_hogreham_stand1;
	self.set (&qfields::ad_th_stand, G->ad_hogreham_stand1);
	// self.ad_th_walk = ad_hogreham_walk1;
	self.set (&qfields::ad_th_walk, G->ad_hogreham_walk1);
	// self.ad_th_run = ad_hogreham_run1;
	self.set (&qfields::ad_th_run, G->ad_hogreham_run1);
	// self.ad_th_die = ad_hogreham_die;
	self.set (&qfields::ad_th_die, G->ad_hogreham_die);
	// self.ad_th_melee = ad_hogreham_melee;
	self.set (&qfields::ad_th_melee, G->ad_hogreham_melee);
	// self.ad_th_missile = ad_hogreham_shoot1;
	self.set (&qfields::ad_th_missile, G->ad_hogreham_shoot1);
	// self.ad_th_pain = ad_hogreham_pain;
	self.set (&qfields::ad_th_pain, G->ad_hogreham_pain);
	// self.ad_th_wakeup = ad_hogreham_wakeup1a;
	self.set (&qfields::ad_th_wakeup, G->ad_hogreham_wakeup1a);
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (self->ammo_rockets < 0.0f)
	{
		self.set (&qfields::ammo_rockets, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 4;
	}
	else if (self->ammo_rockets == 0.0f)
	{
		self.set (&qfields::ammo_rockets, 4.0f);
	}
	// self.ad_classtype = ad_CT_MONHOGREHAM; // new style hunter ogre
	self.set (&qfields::ad_classtype, G->ad_CT_MONHOGREHAM);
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
void ad_hogreham_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_stand1 ();
	QCPP_DONEG();
}
void ad_hogreham_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_stand2 ();
	QCPP_DONEG();
}
void ad_hogreham_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_stand3 ();
	QCPP_DONEG();
}
void ad_hogreham_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_stand4 ();
	QCPP_DONEG();
}
void ad_hogreham_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_stand5 ();
	QCPP_DONEG();
}
void ad_hogreham_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_stand6 ();
	QCPP_DONEG();
}
void ad_hogreham_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_stand7 ();
	QCPP_DONEG();
}
void ad_hogreham_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_stand8 ();
	QCPP_DONEG();
}
void ad_hogreham_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk1 ();
	QCPP_DONEG();
}
void ad_hogreham_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk2 ();
	QCPP_DONEG();
}
void ad_hogreham_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk3 ();
	QCPP_DONEG();
}
void ad_hogreham_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk4 ();
	QCPP_DONEG();
}
void ad_hogreham_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk5 ();
	QCPP_DONEG();
}
void ad_hogreham_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk6 ();
	QCPP_DONEG();
}
void ad_hogreham_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk7 ();
	QCPP_DONEG();
}
void ad_hogreham_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk8 ();
	QCPP_DONEG();
}
void ad_hogreham_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk9 ();
	QCPP_DONEG();
}
void ad_hogreham_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk10 ();
	QCPP_DONEG();
}
void ad_hogreham_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk11 ();
	QCPP_DONEG();
}
void ad_hogreham_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_walk12 ();
	QCPP_DONEG();
}
void ad_hogreham_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_run1 ();
	QCPP_DONEG();
}
void ad_hogreham_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_run2 ();
	QCPP_DONEG();
}
void ad_hogreham_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_run3 ();
	QCPP_DONEG();
}
void ad_hogreham_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_run4 ();
	QCPP_DONEG();
}
void ad_hogreham_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_run5 ();
	QCPP_DONEG();
}
void ad_hogreham_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_run6 ();
	QCPP_DONEG();
}
void ad_hogreham_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_run7 ();
	QCPP_DONEG();
}
void ad_hogreham_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_run8 ();
	QCPP_DONEG();
}
void ad_hogreham_swing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing1 ();
	QCPP_DONEG();
}
void ad_hogreham_swing2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing2 ();
	QCPP_DONEG();
}
void ad_hogreham_swing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing3 ();
	QCPP_DONEG();
}
void ad_hogreham_swing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing4 ();
	QCPP_DONEG();
}
void ad_hogreham_swing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing5 ();
	QCPP_DONEG();
}
void ad_hogreham_swing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing6 ();
	QCPP_DONEG();
}
void ad_hogreham_swing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing7 ();
	QCPP_DONEG();
}
void ad_hogreham_swing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing8 ();
	QCPP_DONEG();
}
void ad_hogreham_swing9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing9 ();
	QCPP_DONEG();
}
void ad_hogreham_swing10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing10 ();
	QCPP_DONEG();
}
void ad_hogreham_swing11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing11 ();
	QCPP_DONEG();
}
void ad_hogreham_swing12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing12 ();
	QCPP_DONEG();
}
void ad_hogreham_swing13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing13 ();
	QCPP_DONEG();
}
void ad_hogreham_swing14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_swing14 ();
	QCPP_DONEG();
}
void ad_hogreham_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash1 ();
	QCPP_DONEG();
}
void ad_hogreham_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash2 ();
	QCPP_DONEG();
}
void ad_hogreham_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash3 ();
	QCPP_DONEG();
}
void ad_hogreham_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash4 ();
	QCPP_DONEG();
}
void ad_hogreham_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash5 ();
	QCPP_DONEG();
}
void ad_hogreham_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash6 ();
	QCPP_DONEG();
}
void ad_hogreham_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash7 ();
	QCPP_DONEG();
}
void ad_hogreham_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash8 ();
	QCPP_DONEG();
}
void ad_hogreham_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash9 ();
	QCPP_DONEG();
}
void ad_hogreham_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash10 ();
	QCPP_DONEG();
}
void ad_hogreham_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash11 ();
	QCPP_DONEG();
}
void ad_hogreham_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash12 ();
	QCPP_DONEG();
}
void ad_hogreham_smash13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash13 ();
	QCPP_DONEG();
}
void ad_hogreham_smash14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_smash14 ();
	QCPP_DONEG();
}
void ad_hogreham_slam1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam1 ();
	QCPP_DONEG();
}
void ad_hogreham_slam2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam2 ();
	QCPP_DONEG();
}
void ad_hogreham_slam3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam3 ();
	QCPP_DONEG();
}
void ad_hogreham_slam4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam4 ();
	QCPP_DONEG();
}
void ad_hogreham_slam5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam5 ();
	QCPP_DONEG();
}
void ad_hogreham_slam6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam6 ();
	QCPP_DONEG();
}
void ad_hogreham_slam7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam7 ();
	QCPP_DONEG();
}
void ad_hogreham_slam8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam8 ();
	QCPP_DONEG();
}
void ad_hogreham_slam9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam9 ();
	QCPP_DONEG();
}
void ad_hogreham_slam10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam10 ();
	QCPP_DONEG();
}
void ad_hogreham_slam11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam11 ();
	QCPP_DONEG();
}
void ad_hogreham_slam12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam12 ();
	QCPP_DONEG();
}
void ad_hogreham_slam13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam13 ();
	QCPP_DONEG();
}
void ad_hogreham_slam14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam14 ();
	QCPP_DONEG();
}
void ad_hogreham_slam15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam15 ();
	QCPP_DONEG();
}
void ad_hogreham_slam16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam16 ();
	QCPP_DONEG();
}
void ad_hogreham_slam17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_slam17 ();
	QCPP_DONEG();
}
void ad_hogreham_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_melee ();
	QCPP_DONEG();
}
void ad_hogreham_shoot1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_shoot1 ();
	QCPP_DONEG();
}
void ad_hogreham_shoot2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_shoot2 ();
	QCPP_DONEG();
}
void ad_hogreham_shoot3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_shoot3 ();
	QCPP_DONEG();
}
void ad_hogreham_shoot4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_shoot4 ();
	QCPP_DONEG();
}
void ad_hogreham_shoot5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_shoot5 ();
	QCPP_DONEG();
}
void ad_hogreham_shoot6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_shoot6 ();
	QCPP_DONEG();
}
void ad_hogreham_shoot7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_shoot7 ();
	QCPP_DONEG();
}
void ad_hogreham_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painA1 ();
	QCPP_DONEG();
}
void ad_hogreham_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painA2 ();
	QCPP_DONEG();
}
void ad_hogreham_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painA3 ();
	QCPP_DONEG();
}
void ad_hogreham_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painA4 ();
	QCPP_DONEG();
}
void ad_hogreham_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painA5 ();
	QCPP_DONEG();
}
void ad_hogreham_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB1 ();
	QCPP_DONEG();
}
void ad_hogreham_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB2 ();
	QCPP_DONEG();
}
void ad_hogreham_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB3 ();
	QCPP_DONEG();
}
void ad_hogreham_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB4 ();
	QCPP_DONEG();
}
void ad_hogreham_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB5 ();
	QCPP_DONEG();
}
void ad_hogreham_painB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB6 ();
	QCPP_DONEG();
}
void ad_hogreham_painB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB7 ();
	QCPP_DONEG();
}
void ad_hogreham_painB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB8 ();
	QCPP_DONEG();
}
void ad_hogreham_painB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB9 ();
	QCPP_DONEG();
}
void ad_hogreham_painB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB10 ();
	QCPP_DONEG();
}
void ad_hogreham_painB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB11 ();
	QCPP_DONEG();
}
void ad_hogreham_painB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB12 ();
	QCPP_DONEG();
}
void ad_hogreham_painB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painB13 ();
	QCPP_DONEG();
}
void ad_hogreham_painC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC1 ();
	QCPP_DONEG();
}
void ad_hogreham_painC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC2 ();
	QCPP_DONEG();
}
void ad_hogreham_painC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC3 ();
	QCPP_DONEG();
}
void ad_hogreham_painC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC4 ();
	QCPP_DONEG();
}
void ad_hogreham_painC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC5 ();
	QCPP_DONEG();
}
void ad_hogreham_painC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC6 ();
	QCPP_DONEG();
}
void ad_hogreham_painC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC7 ();
	QCPP_DONEG();
}
void ad_hogreham_painC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC8 ();
	QCPP_DONEG();
}
void ad_hogreham_painC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC9 ();
	QCPP_DONEG();
}
void ad_hogreham_painC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC10 ();
	QCPP_DONEG();
}
void ad_hogreham_painC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC11 ();
	QCPP_DONEG();
}
void ad_hogreham_painC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC12 ();
	QCPP_DONEG();
}
void ad_hogreham_painC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC13 ();
	QCPP_DONEG();
}
void ad_hogreham_painC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC14 ();
	QCPP_DONEG();
}
void ad_hogreham_painC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC15 ();
	QCPP_DONEG();
}
void ad_hogreham_painC16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC16 ();
	QCPP_DONEG();
}
void ad_hogreham_painC17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_painC17 ();
	QCPP_DONEG();
}
void ad_hogreham_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_hogreham_dieA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieA1 ();
	QCPP_DONEG();
}
void ad_hogreham_dieA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieA2 ();
	QCPP_DONEG();
}
void ad_hogreham_dieA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieA3 ();
	QCPP_DONEG();
}
void ad_hogreham_dieA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieA4 ();
	QCPP_DONEG();
}
void ad_hogreham_dieA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieA5 ();
	QCPP_DONEG();
}
void ad_hogreham_dieA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieA6 ();
	QCPP_DONEG();
}
void ad_hogreham_dieA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieA7 ();
	QCPP_DONEG();
}
void ad_hogreham_dieA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieA8 ();
	QCPP_DONEG();
}
void ad_hogreham_dieA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieA9 ();
	QCPP_DONEG();
}
void ad_hogreham_dieA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieA10 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB1 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB2 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB3 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB4 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB5 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB6 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB7 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB8 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB9 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB10 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB11 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB12 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB13 ();
	QCPP_DONEG();
}
void ad_hogreham_dieB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_dieB14 ();
	QCPP_DONEG();
}
void ad_hogreham_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_die ();
	QCPP_DONEG();
}
void ad_hogreham_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_sound (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_hogreham_wakeup1a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_wakeup1a ();
	QCPP_DONEG();
}
void ad_hogreham_wakeup2a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_wakeup2a ();
	QCPP_DONEG();
}
void ad_hogreham_wakeup3a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_wakeup3a ();
	QCPP_DONEG();
}
void ad_hogreham_wakeup4a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_wakeup4a ();
	QCPP_DONEG();
}
void ad_hogreham_wakeup5a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_wakeup5a ();
	QCPP_DONEG();
}
void ad_hogreham_wakeup6a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_wakeup6a ();
	QCPP_DONEG();
}
void ad_hogreham_wakeup7a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_wakeup7a ();
	QCPP_DONEG();
}
void ad_hogreham_wakeup8a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_wakeup8a ();
	QCPP_DONEG();
}
void ad_hogreham_wakeup9a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogreham_wakeup9a ();
	QCPP_DONEG();
}
void ad_monster_hogreham ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_hogreham ();
	QCPP_DONEG();
}
} // namespace qct
