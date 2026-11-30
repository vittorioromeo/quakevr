// ad_mon_enforcer.cpp -- the game code of QuakeC's ad/ad_mon_enforcer.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_enforcer.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/ad/ad_mon_enforcer.h"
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
constexpr int ad_enf_stand1 = 12233;
constexpr int ad_enf_stand2 = 12234;
constexpr int ad_enf_stand3 = 12235;
constexpr int ad_enf_stand4 = 12236;
constexpr int ad_enf_stand5 = 12237;
constexpr int ad_enf_stand6 = 12238;
constexpr int ad_enf_stand7 = 12239;
constexpr int ad_enf_walk1 = 12240;
constexpr int ad_enf_walk2 = 12241;
constexpr int ad_enf_walk3 = 12242;
constexpr int ad_enf_walk4 = 12243;
constexpr int ad_enf_walk5 = 12244;
constexpr int ad_enf_walk6 = 12245;
constexpr int ad_enf_walk7 = 12246;
constexpr int ad_enf_walk8 = 12247;
constexpr int ad_enf_walk9 = 12248;
constexpr int ad_enf_walk10 = 12249;
constexpr int ad_enf_walk11 = 12250;
constexpr int ad_enf_walk12 = 12251;
constexpr int ad_enf_walk13 = 12252;
constexpr int ad_enf_walk14 = 12253;
constexpr int ad_enf_walk15 = 12254;
constexpr int ad_enf_walk16 = 12255;
constexpr int ad_enf_run1 = 12256;
constexpr int ad_enf_run2 = 12257;
constexpr int ad_enf_run3 = 12258;
constexpr int ad_enf_run4 = 12259;
constexpr int ad_enf_run5 = 12260;
constexpr int ad_enf_run6 = 12261;
constexpr int ad_enf_run7 = 12262;
constexpr int ad_enf_run8 = 12263;
constexpr int ad_enforcer_fire = 12264;
constexpr int ad_enf_atk1 = 12265;
constexpr int ad_enf_atk2 = 12266;
constexpr int ad_enf_atk3 = 12267;
constexpr int ad_enf_atk4 = 12268;
constexpr int ad_enf_atk5 = 12269;
constexpr int ad_enf_atk6 = 12270;
constexpr int ad_enf_atk7 = 12271;
constexpr int ad_enf_atk8 = 12272;
constexpr int ad_enf_atk9 = 12273;
constexpr int ad_enf_atk10 = 12274;
constexpr int ad_enf_atk11 = 12275;
constexpr int ad_enf_atk12 = 12276;
constexpr int ad_enf_atk13 = 12277;
constexpr int ad_enf_atk14 = 12278;
constexpr int ad_defender_ssg = 12279;
constexpr int ad_def_atkssg1 = 12280;
constexpr int ad_def_atkssg2 = 12281;
constexpr int ad_def_atkssg3 = 12282;
constexpr int ad_def_atkssg4 = 12283;
constexpr int ad_def_atkssg5 = 12284;
constexpr int ad_def_atkssg6 = 12285;
constexpr int ad_def_atkssg7 = 12286;
constexpr int ad_def_atkssg8 = 12287;
constexpr int ad_def_atkssg9 = 12288;
constexpr int ad_def_atkssg10 = 12289;
constexpr int ad_def_atkgl1 = 12290;
constexpr int ad_def_atkgl2 = 12291;
constexpr int ad_def_atkgl3 = 12292;
constexpr int ad_def_atkgl4 = 12293;
constexpr int ad_def_atkgl5 = 12294;
constexpr int ad_def_atkgl6 = 12295;
constexpr int ad_def_atkgl7 = 12296;
constexpr int ad_def_atkgl8 = 12297;
constexpr int ad_def_atkgl9 = 12298;
constexpr int ad_def_atkgl10 = 12299;
constexpr int ad_eliminator_fire = 12300;
constexpr int ad_elim_atk1 = 12301;
constexpr int ad_elim_atk2 = 12302;
constexpr int ad_elim_atk3 = 12303;
constexpr int ad_elim_atk4 = 12304;
constexpr int ad_elim_atk5 = 12305;
constexpr int ad_elim_atk6 = 12306;
constexpr int ad_elim_atk7 = 12307;
constexpr int ad_elim_atk8 = 12308;
constexpr int ad_elim_atk9 = 12309;
constexpr int ad_elim_atk10 = 12310;
constexpr int ad_elim_atk11 = 12311;
constexpr int ad_elim_atk12 = 12312;
constexpr int ad_elim_atk13 = 12313;
constexpr int ad_elim_atk14 = 12314;
constexpr int ad_enf_paina1 = 12315;
constexpr int ad_enf_paina2 = 12316;
constexpr int ad_enf_paina3 = 12317;
constexpr int ad_enf_paina4 = 12318;
constexpr int ad_enf_painb1 = 12319;
constexpr int ad_enf_painb2 = 12320;
constexpr int ad_enf_painb3 = 12321;
constexpr int ad_enf_painb4 = 12322;
constexpr int ad_enf_painb5 = 12323;
constexpr int ad_enf_painc1 = 12324;
constexpr int ad_enf_painc2 = 12325;
constexpr int ad_enf_painc3 = 12326;
constexpr int ad_enf_painc4 = 12327;
constexpr int ad_enf_painc5 = 12328;
constexpr int ad_enf_painc6 = 12329;
constexpr int ad_enf_painc7 = 12330;
constexpr int ad_enf_painc8 = 12331;
constexpr int ad_enf_paind1 = 12332;
constexpr int ad_enf_paind2 = 12333;
constexpr int ad_enf_paind3 = 12334;
constexpr int ad_enf_paind4 = 12335;
constexpr int ad_enf_paind5 = 12336;
constexpr int ad_enf_paind6 = 12337;
constexpr int ad_enf_paind7 = 12338;
constexpr int ad_enf_paind8 = 12339;
constexpr int ad_enf_paind9 = 12340;
constexpr int ad_enf_paind10 = 12341;
constexpr int ad_enf_paind11 = 12342;
constexpr int ad_enf_paind12 = 12343;
constexpr int ad_enf_paind13 = 12344;
constexpr int ad_enf_paind14 = 12345;
constexpr int ad_enf_paind15 = 12346;
constexpr int ad_enf_paind16 = 12347;
constexpr int ad_enf_paind17 = 12348;
constexpr int ad_enf_paind18 = 12349;
constexpr int ad_enf_paind19 = 12350;
constexpr int ad_enf_pain = 12351;
constexpr int ad_enf_die1 = 12352;
constexpr int ad_enf_die2 = 12353;
constexpr int ad_enf_die3 = 12354;
constexpr int ad_enf_die4 = 12355;
constexpr int ad_enf_die5 = 12356;
constexpr int ad_enf_die6 = 12357;
constexpr int ad_enf_die7 = 12358;
constexpr int ad_enf_die8 = 12359;
constexpr int ad_enf_die9 = 12360;
constexpr int ad_enf_die10 = 12361;
constexpr int ad_enf_die11 = 12362;
constexpr int ad_enf_die12 = 12363;
constexpr int ad_enf_die13 = 12364;
constexpr int ad_enf_die14 = 12365;
constexpr int ad_enf_fdie1 = 12366;
constexpr int ad_enf_fdie2 = 12367;
constexpr int ad_enf_fdie3 = 12368;
constexpr int ad_enf_fdie4 = 12369;
constexpr int ad_enf_fdie5 = 12370;
constexpr int ad_enf_fdie6 = 12371;
constexpr int ad_enf_fdie7 = 12372;
constexpr int ad_enf_fdie8 = 12373;
constexpr int ad_enf_fdie9 = 12374;
constexpr int ad_enf_fdie10 = 12375;
constexpr int ad_enf_fdie11 = 12376;
constexpr int ad_enf_die = 12377;
constexpr int ad_monster_base_enforcer = 12378;
constexpr int ad_monster_enforcer = 12379;
constexpr int ad_monster_defender = 12380;
constexpr int ad_monster_eliminator = 12381;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// ad/ad_mon_enforcer.qc:40
void ad_enf_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand1, 2);
	// void() ad_enf_stand1 =[ $stand1, ad_enf_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_enf_stand2);
	QCPP_CALL(543686, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(543687, 0, qct::ad_ai_stand);
}

// ad/ad_mon_enforcer.qc:41
void ad_enf_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand2, 2);
	// void() ad_enf_stand2 =[ $stand2, ad_enf_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_enf_stand3);
	QCPP_CALL(543690, 0, qct::ad_ai_stand);
}

// ad/ad_mon_enforcer.qc:42
void ad_enf_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand3, 2);
	// void() ad_enf_stand3 =[ $stand3, ad_enf_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_enf_stand4);
	QCPP_CALL(543693, 0, qct::ad_ai_stand);
}

// ad/ad_mon_enforcer.qc:43
void ad_enf_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand4, 2);
	// void() ad_enf_stand4 =[ $stand4, ad_enf_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_enf_stand5);
	QCPP_CALL(543696, 0, qct::ad_ai_stand);
}

// ad/ad_mon_enforcer.qc:44
void ad_enf_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand5, 2);
	// void() ad_enf_stand5 =[ $stand5, ad_enf_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_enf_stand6);
	QCPP_CALL(543699, 0, qct::ad_ai_stand);
}

// ad/ad_mon_enforcer.qc:45
void ad_enf_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand6, 2);
	// void() ad_enf_stand6 =[ $stand6, ad_enf_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_enf_stand7);
	QCPP_CALL(543702, 0, qct::ad_ai_stand);
}

// ad/ad_mon_enforcer.qc:46
void ad_enf_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_stand7, 2);
	// void() ad_enf_stand7 =[ $stand7, ad_enf_stand1 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_enf_stand1);
	QCPP_CALL(543705, 0, qct::ad_ai_stand);
}

// ad/ad_mon_enforcer.qc:49
void ad_enf_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk1, 2);
	// void() ad_enf_walk1 =[ $walk1,  ad_enf_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	QCPP_STATE(7.0f, G->ad_enf_walk2);
	QCPP_CALL(543708, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543710, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:50
void ad_enf_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk2, 3);
	// void() ad_enf_walk2 =[ $walk2,  ad_enf_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(8.0f, G->ad_enf_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543714, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(543716, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:51
void ad_enf_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk3, 3);
	// void() ad_enf_walk3 =[ $walk3,  ad_enf_walk4 ] {ad_ai_walk(4);};
	QCPP_STATE(9.0f, G->ad_enf_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(543720, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:52
void ad_enf_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk4, 3);
	// void() ad_enf_walk4 =[ $walk4,  ad_enf_walk5 ] {ad_ai_walk(3);};
	QCPP_STATE(10.0f, G->ad_enf_walk5);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(543724, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:53
void ad_enf_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk5, 3);
	// void() ad_enf_walk5 =[ $walk5,  ad_enf_walk6 ] {ad_ai_walk(1);};
	QCPP_STATE(11.0f, G->ad_enf_walk6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(543728, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:54
void ad_enf_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk6, 3);
	// void() ad_enf_walk6 =[ $walk6,  ad_enf_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(12.0f, G->ad_enf_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543732, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:55
void ad_enf_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk7, 3);
	// void() ad_enf_walk7 =[ $walk7,  ad_enf_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(13.0f, G->ad_enf_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543736, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:56
void ad_enf_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk8, 3);
	// void() ad_enf_walk8 =[ $walk8,  ad_enf_walk9 ] {ad_ai_walk(1);};
	QCPP_STATE(14.0f, G->ad_enf_walk9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(543740, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:57
void ad_enf_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk9, 3);
	// void() ad_enf_walk9 =[ $walk9,  ad_enf_walk10 ] {ad_ai_walk(2);};
	QCPP_STATE(15.0f, G->ad_enf_walk10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543744, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:58
void ad_enf_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk10, 3);
	// void() ad_enf_walk10 =[ $walk10, ad_enf_walk11 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(16.0f, G->ad_enf_walk11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543748, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(543750, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:59
void ad_enf_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk11, 3);
	// void() ad_enf_walk11 =[ $walk11, ad_enf_walk12 ] {ad_ai_walk(4);};
	QCPP_STATE(17.0f, G->ad_enf_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(543754, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:60
void ad_enf_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk12, 3);
	// void() ad_enf_walk12 =[ $walk12, ad_enf_walk13 ] {ad_ai_walk(1);};
	QCPP_STATE(18.0f, G->ad_enf_walk13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(543758, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:61
void ad_enf_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk13, 3);
	// void() ad_enf_walk13 =[ $walk13, ad_enf_walk14 ] {ad_ai_walk(2);};
	QCPP_STATE(19.0f, G->ad_enf_walk14);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543762, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:62
void ad_enf_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk14, 3);
	// void() ad_enf_walk14 =[ $walk14, ad_enf_walk15 ] {ad_ai_walk(3);};
	QCPP_STATE(20.0f, G->ad_enf_walk15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(543766, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:63
void ad_enf_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk15, 3);
	// void() ad_enf_walk15 =[ $walk15, ad_enf_walk16 ] {ad_ai_walk(4);};
	QCPP_STATE(21.0f, G->ad_enf_walk16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(543770, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:64
void ad_enf_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_walk16, 3);
	// void() ad_enf_walk16 =[ $walk16, ad_enf_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(22.0f, G->ad_enf_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(543774, 1, qct::ad_ai_walk);
}

// ad/ad_mon_enforcer.qc:67
void ad_enf_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run1, 2);
	// void() ad_enf_run1 =[ $run1,  ad_enf_run2 ] {ad_monster_idle_sound(); ad_ai_run(18);};
	QCPP_STATE(23.0f, G->ad_enf_run2);
	QCPP_CALL(543777, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(543779, 1, qct::ad_ai_run);
}

// ad/ad_mon_enforcer.qc:68
void ad_enf_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run2, 3);
	// void() ad_enf_run2 =[ $run2,  ad_enf_run3 ] {ad_ai_run(14);};
	QCPP_STATE(24.0f, G->ad_enf_run3);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(543783, 1, qct::ad_ai_run);
}

// ad/ad_mon_enforcer.qc:69
void ad_enf_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run3, 3);
	// void() ad_enf_run3 =[ $run3,  ad_enf_run4 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(7);};
	QCPP_STATE(25.0f, G->ad_enf_run4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543787, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(543789, 1, qct::ad_ai_run);
}

// ad/ad_mon_enforcer.qc:70
void ad_enf_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run4, 3);
	// void() ad_enf_run4 =[ $run4,  ad_enf_run5 ] {ad_ai_run(12);};
	QCPP_STATE(26.0f, G->ad_enf_run5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(543793, 1, qct::ad_ai_run);
}

// ad/ad_mon_enforcer.qc:71
void ad_enf_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run5, 3);
	// void() ad_enf_run5 =[ $run5,  ad_enf_run6 ] {ad_ai_run(14);};
	QCPP_STATE(27.0f, G->ad_enf_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(543797, 1, qct::ad_ai_run);
}

// ad/ad_mon_enforcer.qc:72
void ad_enf_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run6, 3);
	// void() ad_enf_run6 =[ $run6,  ad_enf_run7 ] {ad_ai_run(14);};
	QCPP_STATE(28.0f, G->ad_enf_run7);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(543801, 1, qct::ad_ai_run);
}

// ad/ad_mon_enforcer.qc:73
void ad_enf_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run7, 3);
	// void() ad_enf_run7 =[ $run7,  ad_enf_run8 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(7);};
	QCPP_STATE(29.0f, G->ad_enf_run8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543805, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(543807, 1, qct::ad_ai_run);
}

// ad/ad_mon_enforcer.qc:74
void ad_enf_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_run8, 3);
	// void() ad_enf_run8 =[ $run8,  ad_enf_run1 ] {ad_ai_run(11);};
	QCPP_STATE(30.0f, G->ad_enf_run1);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(543811, 1, qct::ad_ai_run);
}

// ad/ad_mon_enforcer.qc:80
void ad_enforcer_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enforcer_fire, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_enforcer_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_enforcer_fire.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_LASER_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, G->ad_SOUND_LASER_FIRE, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize(E(self->enemy)->origin - self->origin);
	// ad_launch_projectile(ad_org, ad_vec, ad_CT_PROJ_LASER, ad_SPEED_LASER);
	qc::ad_launch_projectile(ad_org, ad_vec, G->ad_CT_PROJ_LASER, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
}

// ad/ad_mon_enforcer.qc:99
void ad_enf_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk1, 2);
	// void() ad_enf_atk1 =[ $attack1, ad_enf_atk2 ] {};
	QCPP_STATE(31.0f, G->ad_enf_atk2);
}

// ad/ad_mon_enforcer.qc:100
void ad_enf_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk2, 3);
	// void() ad_enf_atk2 =[ $attack2, ad_enf_atk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_enf_atk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543858, 1, qct::ad_monster_footstep);
	QCPP_CALL(543859, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:101
void ad_enf_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk3, 2);
	// void() ad_enf_atk3 =[ $attack3, ad_enf_atk4 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_enf_atk4);
	QCPP_CALL(543862, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:102
void ad_enf_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk4, 2);
	// void() ad_enf_atk4 =[ $attack4, ad_enf_atk5 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_enf_atk5);
	QCPP_CALL(543865, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:103
void ad_enf_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk5, 2);
	// void() ad_enf_atk5 =[ $attack5, ad_enf_atk6 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_enf_atk6);
	QCPP_CALL(543868, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:104
void ad_enf_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk6, 2);
	// void() ad_enf_atk6 =[ $attack6, ad_enf_atk7 ] {ad_enforcer_fire();};
	QCPP_STATE(36.0f, G->ad_enf_atk7);
	QCPP_CALL(543871, 0, qct::ad_enforcer_fire);
}

// ad/ad_mon_enforcer.qc:105
void ad_enf_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk7, 2);
	// void() ad_enf_atk7 =[ $attack7, ad_enf_atk8 ] {};
	QCPP_STATE(37.0f, G->ad_enf_atk8);
}

// ad/ad_mon_enforcer.qc:106
void ad_enf_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk8, 2);
	// void() ad_enf_atk8 =[ $attack8, ad_enf_atk9 ] {};
	QCPP_STATE(38.0f, G->ad_enf_atk9);
}

// ad/ad_mon_enforcer.qc:107
void ad_enf_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk9, 2);
	// void() ad_enf_atk9 =[ $attack5, ad_enf_atk10 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_enf_atk10);
	QCPP_CALL(543878, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:108
void ad_enf_atk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk10, 2);
	// void() ad_enf_atk10 =[ $attack6, ad_enf_atk11 ] {ad_ai_face();ad_enforcer_fire();};
	QCPP_STATE(36.0f, G->ad_enf_atk11);
	QCPP_CALL(543881, 0, qct::ad_ai_face);
	QCPP_CALL(543882, 0, qct::ad_enforcer_fire);
}

// ad/ad_mon_enforcer.qc:109
void ad_enf_atk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk11, 2);
	// void() ad_enf_atk11 =[ $attack7, ad_enf_atk12 ] {};
	QCPP_STATE(37.0f, G->ad_enf_atk12);
}

// ad/ad_mon_enforcer.qc:110
void ad_enf_atk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk12, 2);
	// void() ad_enf_atk12 =[ $attack8, ad_enf_atk13 ] {};
	QCPP_STATE(38.0f, G->ad_enf_atk13);
}

// ad/ad_mon_enforcer.qc:111
void ad_enf_atk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk13, 2);
	// void() ad_enf_atk13 =[ $attack9, ad_enf_atk14 ] {ad_ai_face();};
	QCPP_STATE(39.0f, G->ad_enf_atk14);
	QCPP_CALL(543889, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:112
void ad_enf_atk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_atk14, 2);
	// void() ad_enf_atk14 =[ $attack10, ad_enf_run1 ] {ad_ai_face();ad_SUB_CheckRefire (ad_enf_atk1);};
	QCPP_STATE(40.0f, G->ad_enf_run1);
	QCPP_CALL(543892, 0, qct::ad_ai_face);
	I(OFS_PARM0) = G->ad_enf_atk1.num ();
	QCPP_CALL(543894, 1, qct::ad_SUB_CheckRefire);
}

// ad/ad_mon_enforcer.qc:118
void ad_defender_ssg ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_defender_ssg, 3);
	float t0;
	// if (VR_AimCone_Wait(ad_defender_ssg, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_defender_ssg.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (!self.enemy) return;
	if (!E(G->self)->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	game::self ().set (&qfields::effects, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "enforcer/def_ssg_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(68757, "enforcer/def_ssg_fire.wav"), 1.0f, G->TRUE_);
	// if (ad_query_configflag(ad_SVR_SHOTGPROJ))
	t0 = qc::ad_query_configflag(G->SPAWNFLAG_SF_AI_BBOX_CHECK_) != 0.0f;
	if (QI(t0))
	{
		// ad_FireBullets (ad_QUANTITY_DEFENDER, ad_SPREAD_DEF);
		qc::ad_FireBullets(G->MOVETYPE_BOUNCE_, G->ad_SPREAD_DEF);
		// };
		return;
	}
	// ad_Launch_Shells(ad_QUANTITY_DEFENDER, ad_SPREAD_DEF, ad_CT_PROJ_SG);
	qc::ad_Launch_Shells(G->MOVETYPE_BOUNCE_, G->ad_SPREAD_DEF, G->ad_CT_PROJ_SG);
	// ad_Launch_ShellCasing(2);
	qc::ad_Launch_ShellCasing(2.0f);
	// };
}

// ad/ad_mon_enforcer.qc:137
void ad_def_atkssg1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg1, 7);
	// void() ad_def_atkssg1 =[ $attack1, ad_def_atkssg2 ] {
	QCPP_STATE(31.0f, G->ad_def_atkssg2);
	// sound (self, ad_CHAN_WEAPON, "enforcer/def_ssg_load.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68758, "enforcer/def_ssg_load.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(543940, 5, qct::sound);
}

// ad/ad_mon_enforcer.qc:139
void ad_def_atkssg2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg2, 3);
	// void() ad_def_atkssg2 =[ $attack2, ad_def_atkssg3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_def_atkssg3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543944, 1, qct::ad_monster_footstep);
	QCPP_CALL(543945, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:140
void ad_def_atkssg3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg3, 2);
	// void() ad_def_atkssg3 =[ $attack3, ad_def_atkssg4 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_def_atkssg4);
	QCPP_CALL(543948, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:141
void ad_def_atkssg4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg4, 2);
	// void() ad_def_atkssg4 =[ $attack4, ad_def_atkssg5 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_def_atkssg5);
	QCPP_CALL(543951, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:142
void ad_def_atkssg5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg5, 2);
	// void() ad_def_atkssg5 =[ $attack5, ad_def_atkssg6 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_def_atkssg6);
	QCPP_CALL(543954, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:143
void ad_def_atkssg6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg6, 2);
	// void() ad_def_atkssg6 =[ $attack6, ad_def_atkssg7 ] {ad_ai_face();ad_defender_ssg();};
	QCPP_STATE(36.0f, G->ad_def_atkssg7);
	QCPP_CALL(543957, 0, qct::ad_ai_face);
	QCPP_CALL(543958, 0, qct::ad_defender_ssg);
}

// ad/ad_mon_enforcer.qc:144
void ad_def_atkssg7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg7, 2);
	// void() ad_def_atkssg7 =[ $attack7, ad_def_atkssg8 ] {};
	QCPP_STATE(37.0f, G->ad_def_atkssg8);
}

// ad/ad_mon_enforcer.qc:145
void ad_def_atkssg8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg8, 2);
	// void() ad_def_atkssg8 =[ $attack8, ad_def_atkssg9 ] {};
	QCPP_STATE(38.0f, G->ad_def_atkssg9);
}

// ad/ad_mon_enforcer.qc:146
void ad_def_atkssg9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg9, 2);
	// void() ad_def_atkssg9 =[ $attack9, ad_def_atkssg10] {ad_ai_face();};
	QCPP_STATE(39.0f, G->ad_def_atkssg10);
	QCPP_CALL(543965, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:147
void ad_def_atkssg10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkssg10, 3);
	// void() ad_def_atkssg10=[ $attack10, ad_enf_run1 ] {ad_SUB_CheckRefire (ad_def_atkssg1);};
	QCPP_STATE(40.0f, G->ad_enf_run1);
	I(OFS_PARM0) = G->ad_def_atkssg1.num ();
	QCPP_CALL(543969, 1, qct::ad_SUB_CheckRefire);
}

// ad/ad_mon_enforcer.qc:150
void ad_def_atkgl1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl1, 2);
	// void() ad_def_atkgl1 =[ $attack1, ad_def_atkgl2 ] {ad_ai_face();};
	QCPP_STATE(31.0f, G->ad_def_atkgl2);
	QCPP_CALL(543972, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:151
void ad_def_atkgl2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl2, 3);
	// void() ad_def_atkgl2 =[ $attack2, ad_def_atkgl3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_def_atkgl3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(543976, 1, qct::ad_monster_footstep);
	QCPP_CALL(543977, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:152
void ad_def_atkgl3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl3, 2);
	const Ent self = game::self ();
	// void() ad_def_atkgl3 =[ $attack3, ad_def_atkgl4 ] {ad_ai_face();
	QCPP_STATE(33.0f, G->ad_def_atkgl4);
	qc::ad_ai_face();
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound();
	F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed();
	self.set (&qfields::ad_attack_speed, F(OFS_RETURN));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_enforcer.qc:155
void ad_def_atkgl4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl4, 2);
	const Ent self = game::self ();
	// void() ad_def_atkgl4 =[ $attack4, ad_def_atkgl5 ] {ad_ai_face();
	QCPP_STATE(34.0f, G->ad_def_atkgl5);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_enforcer.qc:157
void ad_def_atkgl5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl5, 2);
	const Ent self = game::self ();
	// void() ad_def_atkgl5 =[ $attack5, ad_def_atkgl6 ] {ad_ai_face();
	QCPP_STATE(35.0f, G->ad_def_atkgl6);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(self->ad_attack_elev, self->origin, E(self->enemy)->origin, self->ad_attack_speed);
	self.set (&qfields::ad_attack_elev, F(OFS_RETURN));
}

// ad/ad_mon_enforcer.qc:159
void ad_def_atkgl6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl6, 4);
	const Ent self = game::self ();
	float t0;
	glm::vec3 v0;
	// void() ad_def_atkgl6 =[ $attack6, ad_def_atkgl7 ] {
	QCPP_STATE(36.0f, G->ad_def_atkgl7);
	// if (VR_AimCone_Wait(ad_def_atkgl6, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_def_atkgl6.num (), G->VR_ATT_DAGGER_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// ad_ai_face();
	qc::ad_ai_face();
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.pos1 = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	v0 = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	self.set (&qfields::pos1, v0);
	// ad_MonsterFireGrenade(self.pos1, self.enemy.origin);
	qc::ad_MonsterFireGrenade(self->pos1, E(self->enemy)->origin);
	// };
}

// ad/ad_mon_enforcer.qc:166
void ad_def_atkgl7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl7, 2);
	// void() ad_def_atkgl7 =[ $attack7, ad_def_atkgl8 ] {};
	QCPP_STATE(37.0f, G->ad_def_atkgl8);
}

// ad/ad_mon_enforcer.qc:167
void ad_def_atkgl8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl8, 2);
	// void() ad_def_atkgl8 =[ $attack8, ad_def_atkgl9 ] {};
	QCPP_STATE(38.0f, G->ad_def_atkgl9);
}

// ad/ad_mon_enforcer.qc:168
void ad_def_atkgl9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl9, 2);
	// void() ad_def_atkgl9 =[ $attack9, ad_def_atkgl10] {ad_ai_face();};
	QCPP_STATE(39.0f, G->ad_def_atkgl10);
	QCPP_CALL(544042, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:169
void ad_def_atkgl10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_def_atkgl10, 2);
	// void() ad_def_atkgl10=[ $attack10, ad_enf_run1 ]{ad_ai_face();};
	QCPP_STATE(40.0f, G->ad_enf_run1);
	QCPP_CALL(544045, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:176
void ad_eliminator_fire ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_eliminator_fire, 3);
	const Ent self = game::self ();
	float t0;
	glm::vec3 ad_org, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_eliminator_fire, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_eliminator_fire.num (), G->TRUE_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (!self.enemy) return;
	if (!self->enemy)
	{
		return;
	}
	// if (self.health < 1) return;
	if (self->health < 1.0f)
	{
		return;
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_PLASMA_FIRE, 1, ad_ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, G->ad_SOUND_PLASMA_FIRE, 1.0f, G->TRUE_);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = self->origin;
	ad_org = v0 + qc::ad_attack_vector(self->ad_attack_offset);
	// ad_vec = normalize(self.enemy.origin - self.origin);
	ad_vec = qbi::normalize(E(self->enemy)->origin - self->origin);
	// ad_launch_plasma(ad_org, ad_vec, ad_CT_MONELIMATOR, ad_SPEED_PLASMA);
	qc::ad_launch_plasma(ad_org, ad_vec, G->ad_CT_MONELIMATOR, G->VR_TRAILER_CLEAN_RADIUS_);
	// };
}

// ad/ad_mon_enforcer.qc:195
void ad_elim_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk1, 7);
	// void() ad_elim_atk1 =[ $attack1, ad_elim_atk2 ] {
	QCPP_STATE(31.0f, G->ad_elim_atk2);
	// sound (self, ad_CHAN_WEAPON, "enforcer/elim_pg_load.wav", 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68759, "enforcer/elim_pg_load.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(544094, 5, qct::sound);
}

// ad/ad_mon_enforcer.qc:197
void ad_elim_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk2, 3);
	// void() ad_elim_atk2 =[ $attack2, ad_elim_atk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_face();};
	QCPP_STATE(32.0f, G->ad_elim_atk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544098, 1, qct::ad_monster_footstep);
	QCPP_CALL(544099, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:198
void ad_elim_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk3, 2);
	// void() ad_elim_atk3 =[ $attack3, ad_elim_atk4 ] {ad_ai_face();};
	QCPP_STATE(33.0f, G->ad_elim_atk4);
	QCPP_CALL(544102, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:199
void ad_elim_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk4, 2);
	// void() ad_elim_atk4 =[ $attack4, ad_elim_atk5 ] {ad_ai_face();};
	QCPP_STATE(34.0f, G->ad_elim_atk5);
	QCPP_CALL(544105, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:200
void ad_elim_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk5, 2);
	// void() ad_elim_atk5 =[ $attack5, ad_elim_atk6 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_elim_atk6);
	QCPP_CALL(544108, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:201
void ad_elim_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk6, 2);
	// void() ad_elim_atk6 =[ $attack6, ad_elim_atk7 ] {ad_ai_face();ad_eliminator_fire();};
	QCPP_STATE(36.0f, G->ad_elim_atk7);
	QCPP_CALL(544111, 0, qct::ad_ai_face);
	QCPP_CALL(544112, 0, qct::ad_eliminator_fire);
}

// ad/ad_mon_enforcer.qc:202
void ad_elim_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk7, 2);
	// void() ad_elim_atk7 =[ $attack7, ad_elim_atk8 ] {};
	QCPP_STATE(37.0f, G->ad_elim_atk8);
}

// ad/ad_mon_enforcer.qc:203
void ad_elim_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk8, 2);
	// void() ad_elim_atk8 =[ $attack8, ad_elim_atk9 ] {};
	QCPP_STATE(38.0f, G->ad_elim_atk9);
}

// ad/ad_mon_enforcer.qc:204
void ad_elim_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk9, 2);
	// void() ad_elim_atk9 =[ $attack5, ad_elim_atk10 ] {ad_ai_face();};
	QCPP_STATE(35.0f, G->ad_elim_atk10);
	QCPP_CALL(544119, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:205
void ad_elim_atk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk10, 2);
	// void() ad_elim_atk10 =[ $attack6, ad_elim_atk11 ] {ad_ai_face();ad_eliminator_fire();};
	QCPP_STATE(36.0f, G->ad_elim_atk11);
	QCPP_CALL(544122, 0, qct::ad_ai_face);
	QCPP_CALL(544123, 0, qct::ad_eliminator_fire);
}

// ad/ad_mon_enforcer.qc:206
void ad_elim_atk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk11, 2);
	// void() ad_elim_atk11 =[ $attack7, ad_elim_atk12 ] {};
	QCPP_STATE(37.0f, G->ad_elim_atk12);
}

// ad/ad_mon_enforcer.qc:207
void ad_elim_atk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk12, 2);
	// void() ad_elim_atk12 =[ $attack8, ad_elim_atk13 ] {};
	QCPP_STATE(38.0f, G->ad_elim_atk13);
}

// ad/ad_mon_enforcer.qc:208
void ad_elim_atk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk13, 2);
	// void() ad_elim_atk13 =[ $attack9, ad_elim_atk14 ] {ad_ai_face();};
	QCPP_STATE(39.0f, G->ad_elim_atk14);
	QCPP_CALL(544130, 0, qct::ad_ai_face);
}

// ad/ad_mon_enforcer.qc:209
void ad_elim_atk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_elim_atk14, 2);
	// void() ad_elim_atk14 =[ $attack10, ad_enf_run1 ] {ad_ai_face();ad_SUB_CheckRefire (ad_elim_atk1);};
	QCPP_STATE(40.0f, G->ad_enf_run1);
	QCPP_CALL(544133, 0, qct::ad_ai_face);
	I(OFS_PARM0) = G->ad_elim_atk1.num ();
	QCPP_CALL(544135, 1, qct::ad_SUB_CheckRefire);
}

// ad/ad_mon_enforcer.qc:212
void ad_enf_paina1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paina1, 2);
	// void() ad_enf_paina1 =[ $paina1, ad_enf_paina2 ] {};
	QCPP_STATE(66.0f, G->ad_enf_paina2);
}

// ad/ad_mon_enforcer.qc:213
void ad_enf_paina2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paina2, 2);
	// void() ad_enf_paina2 =[ $paina2, ad_enf_paina3 ] {};
	QCPP_STATE(67.0f, G->ad_enf_paina3);
}

// ad/ad_mon_enforcer.qc:214
void ad_enf_paina3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paina3, 2);
	// void() ad_enf_paina3 =[ $paina3, ad_enf_paina4 ] {};
	QCPP_STATE(68.0f, G->ad_enf_paina4);
}

// ad/ad_mon_enforcer.qc:215
void ad_enf_paina4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paina4, 2);
	// void() ad_enf_paina4 =[ $paina4, ad_enf_run1 ] {};
	QCPP_STATE(69.0f, G->ad_enf_run1);
}

// ad/ad_mon_enforcer.qc:218
void ad_enf_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painb1, 2);
	// void() ad_enf_painb1 =[ $painb1, ad_enf_painb2 ] {};
	QCPP_STATE(70.0f, G->ad_enf_painb2);
}

// ad/ad_mon_enforcer.qc:219
void ad_enf_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painb2, 2);
	// void() ad_enf_painb2 =[ $painb2, ad_enf_painb3 ] {};
	QCPP_STATE(71.0f, G->ad_enf_painb3);
}

// ad/ad_mon_enforcer.qc:220
void ad_enf_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painb3, 2);
	// void() ad_enf_painb3 =[ $painb3, ad_enf_painb4 ] {};
	QCPP_STATE(72.0f, G->ad_enf_painb4);
}

// ad/ad_mon_enforcer.qc:221
void ad_enf_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painb4, 2);
	// void() ad_enf_painb4 =[ $painb4, ad_enf_painb5 ] {};
	QCPP_STATE(73.0f, G->ad_enf_painb5);
}

// ad/ad_mon_enforcer.qc:222
void ad_enf_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painb5, 2);
	// void() ad_enf_painb5 =[ $painb5, ad_enf_run1 ] {};
	QCPP_STATE(74.0f, G->ad_enf_run1);
}

// ad/ad_mon_enforcer.qc:225
void ad_enf_painc1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc1, 2);
	// void() ad_enf_painc1 =[ $painc1, ad_enf_painc2 ] {};
	QCPP_STATE(75.0f, G->ad_enf_painc2);
}

// ad/ad_mon_enforcer.qc:226
void ad_enf_painc2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc2, 3);
	// void() ad_enf_painc2 =[ $painc2, ad_enf_painc3 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(76.0f, G->ad_enf_painc3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544159, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_enforcer.qc:227
void ad_enf_painc3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc3, 2);
	// void() ad_enf_painc3 =[ $painc3, ad_enf_painc4 ] {};
	QCPP_STATE(77.0f, G->ad_enf_painc4);
}

// ad/ad_mon_enforcer.qc:228
void ad_enf_painc4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc4, 2);
	// void() ad_enf_painc4 =[ $painc4, ad_enf_painc5 ] {};
	QCPP_STATE(78.0f, G->ad_enf_painc5);
}

// ad/ad_mon_enforcer.qc:229
void ad_enf_painc5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc5, 2);
	// void() ad_enf_painc5 =[ $painc5, ad_enf_painc6 ] {};
	QCPP_STATE(79.0f, G->ad_enf_painc6);
}

// ad/ad_mon_enforcer.qc:230
void ad_enf_painc6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc6, 2);
	// void() ad_enf_painc6 =[ $painc6, ad_enf_painc7 ] {};
	QCPP_STATE(80.0f, G->ad_enf_painc7);
}

// ad/ad_mon_enforcer.qc:231
void ad_enf_painc7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc7, 2);
	// void() ad_enf_painc7 =[ $painc7, ad_enf_painc8 ] {};
	QCPP_STATE(81.0f, G->ad_enf_painc8);
}

// ad/ad_mon_enforcer.qc:232
void ad_enf_painc8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_painc8, 2);
	// void() ad_enf_painc8 =[ $painc8, ad_enf_run1 ] {};
	QCPP_STATE(82.0f, G->ad_enf_run1);
}

// ad/ad_mon_enforcer.qc:235
void ad_enf_paind1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind1, 2);
	// void() ad_enf_paind1 =[ $paind1, ad_enf_paind2 ] {};
	QCPP_STATE(83.0f, G->ad_enf_paind2);
}

// ad/ad_mon_enforcer.qc:236
void ad_enf_paind2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind2, 2);
	// void() ad_enf_paind2 =[ $paind2, ad_enf_paind3 ] {};
	QCPP_STATE(84.0f, G->ad_enf_paind3);
}

// ad/ad_mon_enforcer.qc:237
void ad_enf_paind3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind3, 3);
	// void() ad_enf_paind3 =[ $paind3, ad_enf_paind4 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(85.0f, G->ad_enf_paind4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(544179, 1, qct::ad_monster_footstep);
}

// ad/ad_mon_enforcer.qc:238
void ad_enf_paind4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind4, 3);
	// void() ad_enf_paind4 =[ $paind4, ad_enf_paind5 ] {ad_ai_painforward(2);};
	QCPP_STATE(86.0f, G->ad_enf_paind5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(544183, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_enforcer.qc:239
void ad_enf_paind5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind5, 3);
	// void() ad_enf_paind5 =[ $paind5, ad_enf_paind6 ] {ad_ai_painforward(1);};
	QCPP_STATE(87.0f, G->ad_enf_paind6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544187, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_enforcer.qc:240
void ad_enf_paind6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind6, 2);
	// void() ad_enf_paind6 =[ $paind6, ad_enf_paind7 ] {};
	QCPP_STATE(88.0f, G->ad_enf_paind7);
}

// ad/ad_mon_enforcer.qc:241
void ad_enf_paind7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind7, 2);
	// void() ad_enf_paind7 =[ $paind7, ad_enf_paind8 ] {};
	QCPP_STATE(89.0f, G->ad_enf_paind8);
}

// ad/ad_mon_enforcer.qc:242
void ad_enf_paind8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind8, 2);
	// void() ad_enf_paind8 =[ $paind8, ad_enf_paind9 ] {};
	QCPP_STATE(90.0f, G->ad_enf_paind9);
}

// ad/ad_mon_enforcer.qc:243
void ad_enf_paind9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind9, 2);
	// void() ad_enf_paind9 =[ $paind9, ad_enf_paind10 ] {};
	QCPP_STATE(91.0f, G->ad_enf_paind10);
}

// ad/ad_mon_enforcer.qc:244
void ad_enf_paind10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind10, 2);
	// void() ad_enf_paind10 =[ $paind10, ad_enf_paind11 ] {};
	QCPP_STATE(92.0f, G->ad_enf_paind11);
}

// ad/ad_mon_enforcer.qc:245
void ad_enf_paind11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind11, 3);
	// void() ad_enf_paind11 =[ $paind11, ad_enf_paind12 ] {ad_ai_painforward(1);};
	QCPP_STATE(93.0f, G->ad_enf_paind12);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544201, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_enforcer.qc:246
void ad_enf_paind12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind12, 3);
	// void() ad_enf_paind12 =[ $paind12, ad_enf_paind13 ] {ad_ai_painforward(1);};
	QCPP_STATE(94.0f, G->ad_enf_paind13);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544205, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_enforcer.qc:247
void ad_enf_paind13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind13, 3);
	// void() ad_enf_paind13 =[ $paind13, ad_enf_paind14 ] {ad_ai_painforward(1);};
	QCPP_STATE(95.0f, G->ad_enf_paind14);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544209, 1, qct::ad_ai_painforward);
}

// ad/ad_mon_enforcer.qc:248
void ad_enf_paind14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind14, 2);
	// void() ad_enf_paind14 =[ $paind14, ad_enf_paind15 ] {};
	QCPP_STATE(96.0f, G->ad_enf_paind15);
}

// ad/ad_mon_enforcer.qc:249
void ad_enf_paind15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind15, 2);
	// void() ad_enf_paind15 =[ $paind15, ad_enf_paind16 ] {};
	QCPP_STATE(97.0f, G->ad_enf_paind16);
}

// ad/ad_mon_enforcer.qc:250
void ad_enf_paind16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind16, 3);
	// void() ad_enf_paind16 =[ $paind16, ad_enf_paind17 ] {ad_ai_pain(1);};
	QCPP_STATE(98.0f, G->ad_enf_paind17);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544217, 1, qct::ad_ai_pain);
}

// ad/ad_mon_enforcer.qc:251
void ad_enf_paind17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind17, 3);
	// void() ad_enf_paind17 =[ $paind17, ad_enf_paind18 ] {ad_ai_pain(1);};
	QCPP_STATE(99.0f, G->ad_enf_paind18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(544221, 1, qct::ad_ai_pain);
}

// ad/ad_mon_enforcer.qc:252
void ad_enf_paind18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind18, 2);
	// void() ad_enf_paind18 =[ $paind18, ad_enf_paind19 ] {};
	QCPP_STATE(100.0f, G->ad_enf_paind19);
}

// ad/ad_mon_enforcer.qc:253
void ad_enf_paind19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_paind19, 2);
	// void() ad_enf_paind19 =[ $paind19, ad_enf_run1 ] {};
	QCPP_STATE(101.0f, G->ad_enf_run1);
}

// ad/ad_mon_enforcer.qc:257
void ad_enf_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_pain, 3);
	const Ent self = game::self ();
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (self->ad_pain_check > 0.0f)
	{
		// self.lip = random ();
		F(OFS_RETURN) = qbi::random();
		self.set (&qfields::lip, F(OFS_RETURN));
		// if (self.lip < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		if (self->lip < 0.5f)
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound.bits ()), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QI(self->ad_pain_sound2.bits ()), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) {
		}
		if (self->ad_pain_check == 1.0f)
		{
			// if (self.lip < 0.2) ad_enf_paina1 ();
			if (self->lip < 0.200000003f)
			{
				qc::ad_enf_paina1();
				// else if (self.lip < 0.4) ad_enf_painb1 ();
				goto s544284;
			}
			if (self->lip < 0.400000006f)
			{
				qc::ad_enf_painb1();
				// else if (self.lip < 0.7) ad_enf_painc1 ();
				goto s544284;
			}
			if (self->lip < 0.699999988f)
			{
				qc::ad_enf_painc1();
				// else {
				goto s544284;
			}
			// self.ad_pain_finished = time + 2;
			self.set (&qfields::ad_pain_finished, G->time + 2.0f);
			// ad_enf_paind1 ();
			qc::ad_enf_paind1();
			// };
			return;
		}
		// else if (self.ad_pain_check == 2) {
		if (self->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.9;
			self.set (&qfields::ad_pain_finished, G->time + 1.89999998f);
			// self.ad_axhitme = 0;
			self.set (&qfields::ad_axhitme, 0.0f);
			// ad_enf_paind1 ();
			qc::ad_enf_paind1();
		}
		// };
	}
s544284:
}

// ad/ad_mon_enforcer.qc:288
void ad_enf_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die1, 2);
	// void() ad_enf_die1 =[ $death1, ad_enf_die2 ] {};
	QCPP_STATE(41.0f, G->ad_enf_die2);
}

// ad/ad_mon_enforcer.qc:289
void ad_enf_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die2, 2);
	// void() ad_enf_die2 =[ $death2, ad_enf_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(42.0f, G->ad_enf_die3);
	QCPP_CALL(544288, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_enforcer.qc:290
void ad_enf_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die3, 2);
	// void() ad_enf_die3 =[ $death3, ad_enf_die4 ] {ad_monster_check_gib();
	QCPP_STATE(43.0f, G->ad_enf_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
}

// ad/ad_mon_enforcer.qc:292
void ad_enf_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die4, 3);
	// void() ad_enf_die4 =[ $death4, ad_enf_die5 ] {ad_ai_forward(14);};
	QCPP_STATE(44.0f, G->ad_enf_die5);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(544300, 1, qct::ad_ai_forward);
}

// ad/ad_mon_enforcer.qc:293
void ad_enf_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die5, 3);
	// void() ad_enf_die5 =[ $death5, ad_enf_die6 ] {ad_ai_forward(2);};
	QCPP_STATE(45.0f, G->ad_enf_die6);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(544304, 1, qct::ad_ai_forward);
}

// ad/ad_mon_enforcer.qc:294
void ad_enf_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die6, 2);
	// void() ad_enf_die6 =[ $death6, ad_enf_die7 ] {};
	QCPP_STATE(46.0f, G->ad_enf_die7);
}

// ad/ad_mon_enforcer.qc:295
void ad_enf_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die7, 2);
	// void() ad_enf_die7 =[ $death7, ad_enf_die8 ] {};
	QCPP_STATE(47.0f, G->ad_enf_die8);
}

// ad/ad_mon_enforcer.qc:296
void ad_enf_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die8, 2);
	// void() ad_enf_die8 =[ $death8, ad_enf_die9 ] {};
	QCPP_STATE(48.0f, G->ad_enf_die9);
}

// ad/ad_mon_enforcer.qc:297
void ad_enf_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die9, 3);
	// void() ad_enf_die9 =[ $death9, ad_enf_die10 ] {ad_ai_forward(3);};
	QCPP_STATE(49.0f, G->ad_enf_die10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(544314, 1, qct::ad_ai_forward);
}

// ad/ad_mon_enforcer.qc:298
void ad_enf_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die10, 3);
	// void() ad_enf_die10 =[ $death10, ad_enf_die11 ] {ad_ai_forward(5);};
	QCPP_STATE(50.0f, G->ad_enf_die11);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544318, 1, qct::ad_ai_forward);
}

// ad/ad_mon_enforcer.qc:299
void ad_enf_die11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die11, 3);
	// void() ad_enf_die11 =[ $death11, ad_enf_die12 ] {ad_ai_forward(5);};
	QCPP_STATE(51.0f, G->ad_enf_die12);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544322, 1, qct::ad_ai_forward);
}

// ad/ad_mon_enforcer.qc:300
void ad_enf_die12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die12, 3);
	// void() ad_enf_die12 =[ $death12, ad_enf_die13 ] {ad_ai_forward(5);};
	QCPP_STATE(52.0f, G->ad_enf_die13);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(544326, 1, qct::ad_ai_forward);
}

// ad/ad_mon_enforcer.qc:301
void ad_enf_die13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die13, 2);
	// void() ad_enf_die13 =[ $death13, ad_enf_die14 ] {ad_monster_death_postcheck();};
	QCPP_STATE(53.0f, G->ad_enf_die14);
	QCPP_CALL(544329, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_enforcer.qc:302
void ad_enf_die14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die14, 2);
	// void() ad_enf_die14 =[ $death14, ad_enf_die14 ] {ad_monster_deadbody_check();};
	QCPP_STATE(54.0f, G->ad_enf_die14);
	QCPP_CALL(544332, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_enforcer.qc:305
void ad_enf_fdie1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie1, 2);
	// void() ad_enf_fdie1 =[ $fdeath1, ad_enf_fdie2 ] {};
	QCPP_STATE(55.0f, G->ad_enf_fdie2);
}

// ad/ad_mon_enforcer.qc:306
void ad_enf_fdie2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie2, 2);
	// void() ad_enf_fdie2 =[ $fdeath2, ad_enf_fdie3 ] {ad_monster_check_gib();};
	QCPP_STATE(56.0f, G->ad_enf_fdie3);
	QCPP_CALL(544337, 0, qct::ad_monster_check_gib);
}

// ad/ad_mon_enforcer.qc:307
void ad_enf_fdie3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie3, 2);
	// void() ad_enf_fdie3 =[ $fdeath3, ad_enf_fdie4 ] {ad_monster_check_gib();
	QCPP_STATE(57.0f, G->ad_enf_fdie4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack();};
	game::self ().set (&qfields::solid, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
}

// ad/ad_mon_enforcer.qc:309
void ad_enf_fdie4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie4, 2);
	// void() ad_enf_fdie4 =[ $fdeath4, ad_enf_fdie5 ] {};
	QCPP_STATE(58.0f, G->ad_enf_fdie5);
}

// ad/ad_mon_enforcer.qc:310
void ad_enf_fdie5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie5, 2);
	// void() ad_enf_fdie5 =[ $fdeath5, ad_enf_fdie6 ] {};
	QCPP_STATE(59.0f, G->ad_enf_fdie6);
}

// ad/ad_mon_enforcer.qc:311
void ad_enf_fdie6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie6, 2);
	// void() ad_enf_fdie6 =[ $fdeath6, ad_enf_fdie7 ] {};
	QCPP_STATE(60.0f, G->ad_enf_fdie7);
}

// ad/ad_mon_enforcer.qc:312
void ad_enf_fdie7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie7, 2);
	// void() ad_enf_fdie7 =[ $fdeath7, ad_enf_fdie8 ] {};
	QCPP_STATE(61.0f, G->ad_enf_fdie8);
}

// ad/ad_mon_enforcer.qc:313
void ad_enf_fdie8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie8, 2);
	// void() ad_enf_fdie8 =[ $fdeath8, ad_enf_fdie9 ] {};
	QCPP_STATE(62.0f, G->ad_enf_fdie9);
}

// ad/ad_mon_enforcer.qc:314
void ad_enf_fdie9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie9, 2);
	// void() ad_enf_fdie9 =[ $fdeath9, ad_enf_fdie10 ] {};
	QCPP_STATE(63.0f, G->ad_enf_fdie10);
}

// ad/ad_mon_enforcer.qc:315
void ad_enf_fdie10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie10, 2);
	// void() ad_enf_fdie10 =[ $fdeath10, ad_enf_fdie11 ] {ad_monster_death_postcheck();};
	QCPP_STATE(64.0f, G->ad_enf_fdie11);
	QCPP_CALL(544360, 0, qct::ad_monster_death_postcheck);
}

// ad/ad_mon_enforcer.qc:316
void ad_enf_fdie11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_fdie11, 2);
	// void() ad_enf_fdie11 =[ $fdeath11, ad_enf_fdie11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(65.0f, G->ad_enf_fdie11);
	QCPP_CALL(544363, 0, qct::ad_monster_deadbody_check);
}

// ad/ad_mon_enforcer.qc:320
void ad_enf_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_enf_die, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "enforcer/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55588, "enforcer/death1.wav"), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_enf_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_enf_die1();
			// };
			return;
		}
		// else ad_enf_fdie1 ();
		qc::ad_enf_fdie1();
	}
	// };
}

// ad/ad_mon_enforcer.qc:336
void ad_monster_base_enforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_base_enforcer, 8);
	const Ent self = game::self ();
	// self.mdl = "progs/mon_enforcer.mdl";
	self.set (&qfields::mdl, game::Str (QSTR(68761, "progs/mon_enforcer.mdl")));
	// self.ad_headmdl = "progs/h_enforcer.mdl";
	self.set (&qfields::ad_headmdl, game::Str (QSTR(68762, "progs/h_enforcer.mdl")));
	// self.ad_gib1mdl = "progs/w_enforcergun.mdl"; // Unique weapon
	self.set (&qfields::ad_gib1mdl, game::Str (QSTR(68763, "progs/w_enforcergun.mdl")));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, self->mdl.bits ());
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, self->ad_headmdl.bits ());
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, self->ad_gib1mdl.bits ());
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	self.set (&qfields::ad_gib1sound, G->VR_MELEE_JUMP_);
	// precache_sound ("enforcer/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(55588, "enforcer/death1.wav"));
	// self.ad_pain_sound = "enforcer/pain1.wav";
	self.set (&qfields::ad_pain_sound, game::Str (QSTR(55592, "enforcer/pain1.wav")));
	// self.ad_pain_sound2 = "enforcer/pain2.wav";
	self.set (&qfields::ad_pain_sound2, game::Str (QSTR(55593, "enforcer/pain2.wav")));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound.bits ());
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, self->ad_pain_sound2.bits ());
	// self.solid = ad_SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;
	self.set (&qfields::movetype, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (self->ad_bboxtype < 1.0f)
	{
		self.set (&qfields::ad_bboxtype, G->AID_LAVA_NAILS_);
	}
	// self.ad_gibhealth = -35;
	self.set (&qfields::ad_gibhealth, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	self.set (&qfields::ad_gibbed, 0.0f);
	// self.ad_pain_flinch = 20;    // low pain threshold
	self.set (&qfields::ad_pain_flinch, 20.0f);
	// self.ad_pain_longanim = ad_TRUE;   // Long pain animation for axe
	self.set (&qfields::ad_pain_longanim, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEHEAVY;  // heavy player
	self.set (&qfields::ad_steptype, G->AID_LAVA_NAILS_);
	// self.ad_attack_offset = '28 8.5 16'; // End of Gun
	self.set (&qfields::ad_attack_offset, glm::vec3(28.0f, 8.5f, 16.0f));
	// if (self.ad_deathstring == "")
	if (QCPP_SEQ(self->ad_deathstring, QSTR(53425, "")))
	{
		// self.ad_deathstring = " was blasted by an Enforcer\n";
		self.set (&qfields::ad_deathstring, game::Str (QSTR(56598, " was blasted by an Enforcer\n")));
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	self.set (&qfields::ad_resist_nails, 0.0f);
	self.set (&qfields::ad_resist_shells, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	self.set (&qfields::ad_resist_cells, 0.0f);
	self.set (&qfields::ad_resist_rockets, 0.0f);
	// if (self.ad_classtype == ad_CT_MONELIMATOR) self.ad_resist_cells = 0.5;
	if (self->ad_classtype == G->ad_CT_MONELIMATOR)
	{
		self.set (&qfields::ad_resist_cells, 0.5f);
		// else if (self.ad_classtype == ad_CT_MONDEFENDER) self.ad_resist_rockets = 0.5;
	}
	else if (self->ad_classtype == G->ad_CT_MONDEFENDER)
	{
		self.set (&qfields::ad_resist_rockets, 0.5f);
	}
	// self.ad_th_stand = ad_enf_stand1;
	self.set (&qfields::ad_th_stand, G->ad_enf_stand1);
	// self.ad_th_walk = ad_enf_walk1;
	self.set (&qfields::ad_th_walk, G->ad_enf_walk1);
	// self.ad_th_run = ad_enf_run1;
	self.set (&qfields::ad_th_run, G->ad_enf_run1);
	// self.ad_th_pain = ad_enf_pain;
	self.set (&qfields::ad_th_pain, G->ad_enf_pain);
	// self.ad_th_die = ad_enf_die;
	self.set (&qfields::ad_th_die, G->ad_enf_die);
	// self.ad_classgroup = ad_CG_ENFORCER;
	self.set (&qfields::ad_classgroup, G->ad_CG_ENFORCER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	self.set (&qfields::ad_classmove, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
}

// ad/ad_mon_enforcer.qc:382
void ad_monster_enforcer ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_enforcer, 1);
	float t0;
	// if (ad_monster_checkrandomizer() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkrandomizer();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONENFORCER;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONENFORCER);
	// precache_model (ad_MODEL_PROJ_LASER); // Originally - progs/laser.mdl
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASER);
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_LASERGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_LASERGRN);
	}
	// if (self.health < 1) self.health = ad_HP_MONENFORCER;
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, G->VR_TD_FROM_);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E(G->self)->ammo_cells < 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 3;
	}
	else if (E(G->self)->ammo_cells == 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 3.0f);
	}
	// self.ad_exactskin = rint((random()*3)-0.5);
	t0 = qbi::random() * 3.0f;
	F(OFS_RETURN) = qbi::rint(t0 + -0.5f);
	game::self ().set (&qfields::ad_exactskin, F(OFS_RETURN));
	// self.ad_gib1skin = 0;
	game::self ().set (&qfields::ad_gib1skin, 0.0f);
	// self.ad_idle_sound = "enforcer/idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, game::Str (QSTR(55591, "enforcer/idle1.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound.bits ());
	// self.ad_sight_count = 4;
	game::self ().set (&qfields::ad_sight_count, 4.0f);
	// self.ad_sight_sound = "enforcer/sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(53647, "enforcer/sight1.wav")));
	// self.ad_sight_sound2 = "enforcer/sight2.wav";
	game::self ().set (&qfields::ad_sight_sound2, game::Str (QSTR(53648, "enforcer/sight2.wav")));
	// self.ad_sight_sound3 = "enforcer/sight3.wav";
	game::self ().set (&qfields::ad_sight_sound3, game::Str (QSTR(53649, "enforcer/sight3.wav")));
	// self.ad_sight_sound4 = "enforcer/sight4.wav";
	game::self ().set (&qfields::ad_sight_sound4, game::Str (QSTR(53650, "enforcer/sight4.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound.bits ());
	// precache_sound (self.ad_sight_sound2);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound2.bits ());
	// precache_sound (self.ad_sight_sound3);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound3.bits ());
	// precache_sound (self.ad_sight_sound4);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound4.bits ());
	// precache_sound (ad_SOUND_LASER_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_FIRE);
	// precache_sound (ad_SOUND_LASER_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_LASER_HIT);
	// self.ad_th_missile = ad_enf_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_enf_atk1);
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer();
	// }
}

// ad/ad_mon_enforcer.qc:427
void ad_monster_defender ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_defender, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_DEFENDER)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONDEFENDER;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONDEFENDER);
	// precache_model (ad_MODEL_PROJ_GRENADE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADE);
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADEGRN);
	}
	// if (self.health < 1) self.health = 100;
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 100.0f);
	}
	// if (self.ammo_shells < 0) self.ammo_shells = 0;
	if (E(G->self)->ammo_shells < 0.0f)
	{
		game::self ().set (&qfields::ammo_shells, 0.0f);
		// else if (self.ammo_shells == 0) self.ammo_shells = 5;
	}
	else if (E(G->self)->ammo_shells == 0.0f)
	{
		game::self ().set (&qfields::ammo_shells, 5.0f);
	}
	// self.ad_exactskin = 3 + rint((random()*3)-0.5);
	t0 = qbi::random() * 3.0f;
	t0 = 3.0f + qbi::rint(t0 + -0.5f);
	game::self ().set (&qfields::ad_exactskin, t0);
	// self.ad_gib1skin = 1;
	game::self ().set (&qfields::ad_gib1skin, 1.0f);
	// self.ad_idle_sound = "enforcer/def_idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, game::Str (QSTR(68767, "enforcer/def_idle1.wav")));
	// self.ad_idle_sound2 = "enforcer/def_idle2.wav";
	game::self ().set (&qfields::ad_idle_sound2, game::Str (QSTR(68768, "enforcer/def_idle2.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound2.bits ());
	// self.ad_sight_sound = "enforcer/def_sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(68769, "enforcer/def_sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound.bits ());
	// precache_sound ("enforcer/def_ssg_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68758, "enforcer/def_ssg_load.wav"));
	// precache_sound ("enforcer/def_ssg_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(68757, "enforcer/def_ssg_fire.wav"));
	// self.ad_th_missile = ad_def_atkgl1;
	game::self ().set (&qfields::ad_th_missile, G->ad_def_atkgl1);
	// self.ad_th_melee = ad_def_atkssg1;
	game::self ().set (&qfields::ad_th_melee, G->ad_def_atkssg1);
	// self.ad_th_checkattack = ad_DefenderCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_DefenderCheckAttack);
	// self.ad_bouncegrenade = ad_TRUE;
	game::self ().set (&qfields::ad_bouncegrenade, G->TRUE_);
	// self.ad_deathstring = " was destroyed by a Defender\n";
	game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(68770, " was destroyed by a Defender\n")));
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer();
	// };
}

// ad/ad_mon_enforcer.qc:471
void ad_monster_eliminator ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ad_monster_eliminator, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_ELIMINATOR)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->AID_LAVA_NAILS_) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// self.ad_classtype = ad_CT_MONELIMATOR;
	game::self ().set (&qfields::ad_classtype, G->ad_CT_MONELIMATOR);
	// precache_model (ad_MODEL_PROJ_PLASMA);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMA);
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		game::self ().set (&qfields::ad_gibtype, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_PLASMAGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_PLASMAGRN);
	}
	// if (self.health < 1) self.health = 120;
	if (E(G->self)->health < 1.0f)
	{
		game::self ().set (&qfields::health, 120.0f);
	}
	// if (self.ammo_cells < 0) self.ammo_cells = 0;
	if (E(G->self)->ammo_cells < 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 0.0f);
		// else if (self.ammo_cells == 0) self.ammo_cells = 5;
	}
	else if (E(G->self)->ammo_cells == 0.0f)
	{
		game::self ().set (&qfields::ammo_cells, 5.0f);
	}
	// self.ad_exactskin = 6 + rint((random()*3)-0.5);
	t0 = qbi::random() * 3.0f;
	t0 = 6.0f + qbi::rint(t0 + -0.5f);
	game::self ().set (&qfields::ad_exactskin, t0);
	// self.ad_gib1skin = 2;
	game::self ().set (&qfields::ad_gib1skin, 2.0f);
	// self.ad_idle_sound = "enforcer/elim_idle1.wav";
	game::self ().set (&qfields::ad_idle_sound, game::Str (QSTR(68771, "enforcer/elim_idle1.wav")));
	// self.ad_idle_sound2 = "enforcer/elim_idle2.wav";
	game::self ().set (&qfields::ad_idle_sound2, game::Str (QSTR(68772, "enforcer/elim_idle2.wav")));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound.bits ());
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_idle_sound2.bits ());
	// self.ad_sight_sound = "enforcer/elim_sight1.wav";
	game::self ().set (&qfields::ad_sight_sound, game::Str (QSTR(68773, "enforcer/elim_sight1.wav")));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, E(G->self)->ad_sight_sound.bits ());
	// precache_sound ("enforcer/elim_pg_load.wav");
	QBUILTIN(qb::precache_sound, QSTR(68759, "enforcer/elim_pg_load.wav"));
	// precache_sound (ad_SOUND_PLASMA_FIRE);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_FIRE);
	// precache_sound (ad_SOUND_PLASMA_HIT);
	QBUILTIN(qb::precache_sound, G->ad_SOUND_PLASMA_HIT);
	// self.ad_th_missile = ad_elim_atk1;
	game::self ().set (&qfields::ad_th_missile, G->ad_elim_atk1);
	// self.ad_th_checkattack = ad_EliminatorCheckAttack;
	game::self ().set (&qfields::ad_th_checkattack, G->ad_EliminatorCheckAttack);
	// self.ad_deathstring = " was assasinated by a Eliminator\n";
	game::self ().set (&qfields::ad_deathstring, game::Str (QSTR(68774, " was assasinated by a Eliminator\n")));
	// ad_monster_base_enforcer();
	qc::ad_monster_base_enforcer();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_enf_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand1 ();
	QCPP_DONEG();
}
void ad_enf_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand2 ();
	QCPP_DONEG();
}
void ad_enf_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand3 ();
	QCPP_DONEG();
}
void ad_enf_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand4 ();
	QCPP_DONEG();
}
void ad_enf_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand5 ();
	QCPP_DONEG();
}
void ad_enf_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand6 ();
	QCPP_DONEG();
}
void ad_enf_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_stand7 ();
	QCPP_DONEG();
}
void ad_enf_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk1 ();
	QCPP_DONEG();
}
void ad_enf_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk2 ();
	QCPP_DONEG();
}
void ad_enf_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk3 ();
	QCPP_DONEG();
}
void ad_enf_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk4 ();
	QCPP_DONEG();
}
void ad_enf_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk5 ();
	QCPP_DONEG();
}
void ad_enf_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk6 ();
	QCPP_DONEG();
}
void ad_enf_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk7 ();
	QCPP_DONEG();
}
void ad_enf_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk8 ();
	QCPP_DONEG();
}
void ad_enf_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk9 ();
	QCPP_DONEG();
}
void ad_enf_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk10 ();
	QCPP_DONEG();
}
void ad_enf_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk11 ();
	QCPP_DONEG();
}
void ad_enf_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk12 ();
	QCPP_DONEG();
}
void ad_enf_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk13 ();
	QCPP_DONEG();
}
void ad_enf_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk14 ();
	QCPP_DONEG();
}
void ad_enf_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk15 ();
	QCPP_DONEG();
}
void ad_enf_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_walk16 ();
	QCPP_DONEG();
}
void ad_enf_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run1 ();
	QCPP_DONEG();
}
void ad_enf_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run2 ();
	QCPP_DONEG();
}
void ad_enf_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run3 ();
	QCPP_DONEG();
}
void ad_enf_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run4 ();
	QCPP_DONEG();
}
void ad_enf_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run5 ();
	QCPP_DONEG();
}
void ad_enf_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run6 ();
	QCPP_DONEG();
}
void ad_enf_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run7 ();
	QCPP_DONEG();
}
void ad_enf_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_run8 ();
	QCPP_DONEG();
}
void ad_enforcer_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_enforcer_fire ();
	QCPP_DONEG();
}
void ad_enf_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk1 ();
	QCPP_DONEG();
}
void ad_enf_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk2 ();
	QCPP_DONEG();
}
void ad_enf_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk3 ();
	QCPP_DONEG();
}
void ad_enf_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk4 ();
	QCPP_DONEG();
}
void ad_enf_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk5 ();
	QCPP_DONEG();
}
void ad_enf_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk6 ();
	QCPP_DONEG();
}
void ad_enf_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk7 ();
	QCPP_DONEG();
}
void ad_enf_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk8 ();
	QCPP_DONEG();
}
void ad_enf_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk9 ();
	QCPP_DONEG();
}
void ad_enf_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk10 ();
	QCPP_DONEG();
}
void ad_enf_atk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk11 ();
	QCPP_DONEG();
}
void ad_enf_atk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk12 ();
	QCPP_DONEG();
}
void ad_enf_atk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk13 ();
	QCPP_DONEG();
}
void ad_enf_atk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_atk14 ();
	QCPP_DONEG();
}
void ad_defender_ssg ()
{
	float *const qg = qcvm->globals;
	qc::ad_defender_ssg ();
	QCPP_DONEG();
}
void ad_def_atkssg1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg1 ();
	QCPP_DONEG();
}
void ad_def_atkssg2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg2 ();
	QCPP_DONEG();
}
void ad_def_atkssg3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg3 ();
	QCPP_DONEG();
}
void ad_def_atkssg4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg4 ();
	QCPP_DONEG();
}
void ad_def_atkssg5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg5 ();
	QCPP_DONEG();
}
void ad_def_atkssg6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg6 ();
	QCPP_DONEG();
}
void ad_def_atkssg7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg7 ();
	QCPP_DONEG();
}
void ad_def_atkssg8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg8 ();
	QCPP_DONEG();
}
void ad_def_atkssg9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg9 ();
	QCPP_DONEG();
}
void ad_def_atkssg10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkssg10 ();
	QCPP_DONEG();
}
void ad_def_atkgl1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl1 ();
	QCPP_DONEG();
}
void ad_def_atkgl2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl2 ();
	QCPP_DONEG();
}
void ad_def_atkgl3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl3 ();
	QCPP_DONEG();
}
void ad_def_atkgl4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl4 ();
	QCPP_DONEG();
}
void ad_def_atkgl5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl5 ();
	QCPP_DONEG();
}
void ad_def_atkgl6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl6 ();
	QCPP_DONEG();
}
void ad_def_atkgl7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl7 ();
	QCPP_DONEG();
}
void ad_def_atkgl8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl8 ();
	QCPP_DONEG();
}
void ad_def_atkgl9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl9 ();
	QCPP_DONEG();
}
void ad_def_atkgl10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_def_atkgl10 ();
	QCPP_DONEG();
}
void ad_eliminator_fire ()
{
	float *const qg = qcvm->globals;
	qc::ad_eliminator_fire ();
	QCPP_DONEG();
}
void ad_elim_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk1 ();
	QCPP_DONEG();
}
void ad_elim_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk2 ();
	QCPP_DONEG();
}
void ad_elim_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk3 ();
	QCPP_DONEG();
}
void ad_elim_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk4 ();
	QCPP_DONEG();
}
void ad_elim_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk5 ();
	QCPP_DONEG();
}
void ad_elim_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk6 ();
	QCPP_DONEG();
}
void ad_elim_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk7 ();
	QCPP_DONEG();
}
void ad_elim_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk8 ();
	QCPP_DONEG();
}
void ad_elim_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk9 ();
	QCPP_DONEG();
}
void ad_elim_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk10 ();
	QCPP_DONEG();
}
void ad_elim_atk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk11 ();
	QCPP_DONEG();
}
void ad_elim_atk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk12 ();
	QCPP_DONEG();
}
void ad_elim_atk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk13 ();
	QCPP_DONEG();
}
void ad_elim_atk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_elim_atk14 ();
	QCPP_DONEG();
}
void ad_enf_paina1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paina1 ();
	QCPP_DONEG();
}
void ad_enf_paina2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paina2 ();
	QCPP_DONEG();
}
void ad_enf_paina3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paina3 ();
	QCPP_DONEG();
}
void ad_enf_paina4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paina4 ();
	QCPP_DONEG();
}
void ad_enf_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painb1 ();
	QCPP_DONEG();
}
void ad_enf_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painb2 ();
	QCPP_DONEG();
}
void ad_enf_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painb3 ();
	QCPP_DONEG();
}
void ad_enf_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painb4 ();
	QCPP_DONEG();
}
void ad_enf_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painb5 ();
	QCPP_DONEG();
}
void ad_enf_painc1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc1 ();
	QCPP_DONEG();
}
void ad_enf_painc2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc2 ();
	QCPP_DONEG();
}
void ad_enf_painc3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc3 ();
	QCPP_DONEG();
}
void ad_enf_painc4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc4 ();
	QCPP_DONEG();
}
void ad_enf_painc5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc5 ();
	QCPP_DONEG();
}
void ad_enf_painc6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc6 ();
	QCPP_DONEG();
}
void ad_enf_painc7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc7 ();
	QCPP_DONEG();
}
void ad_enf_painc8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_painc8 ();
	QCPP_DONEG();
}
void ad_enf_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind1 ();
	QCPP_DONEG();
}
void ad_enf_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind2 ();
	QCPP_DONEG();
}
void ad_enf_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind3 ();
	QCPP_DONEG();
}
void ad_enf_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind4 ();
	QCPP_DONEG();
}
void ad_enf_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind5 ();
	QCPP_DONEG();
}
void ad_enf_paind6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind6 ();
	QCPP_DONEG();
}
void ad_enf_paind7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind7 ();
	QCPP_DONEG();
}
void ad_enf_paind8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind8 ();
	QCPP_DONEG();
}
void ad_enf_paind9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind9 ();
	QCPP_DONEG();
}
void ad_enf_paind10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind10 ();
	QCPP_DONEG();
}
void ad_enf_paind11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind11 ();
	QCPP_DONEG();
}
void ad_enf_paind12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind12 ();
	QCPP_DONEG();
}
void ad_enf_paind13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind13 ();
	QCPP_DONEG();
}
void ad_enf_paind14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind14 ();
	QCPP_DONEG();
}
void ad_enf_paind15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind15 ();
	QCPP_DONEG();
}
void ad_enf_paind16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind16 ();
	QCPP_DONEG();
}
void ad_enf_paind17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind17 ();
	QCPP_DONEG();
}
void ad_enf_paind18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind18 ();
	QCPP_DONEG();
}
void ad_enf_paind19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_paind19 ();
	QCPP_DONEG();
}
void ad_enf_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_enf_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die1 ();
	QCPP_DONEG();
}
void ad_enf_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die2 ();
	QCPP_DONEG();
}
void ad_enf_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die3 ();
	QCPP_DONEG();
}
void ad_enf_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die4 ();
	QCPP_DONEG();
}
void ad_enf_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die5 ();
	QCPP_DONEG();
}
void ad_enf_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die6 ();
	QCPP_DONEG();
}
void ad_enf_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die7 ();
	QCPP_DONEG();
}
void ad_enf_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die8 ();
	QCPP_DONEG();
}
void ad_enf_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die9 ();
	QCPP_DONEG();
}
void ad_enf_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die10 ();
	QCPP_DONEG();
}
void ad_enf_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die11 ();
	QCPP_DONEG();
}
void ad_enf_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die12 ();
	QCPP_DONEG();
}
void ad_enf_die13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die13 ();
	QCPP_DONEG();
}
void ad_enf_die14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die14 ();
	QCPP_DONEG();
}
void ad_enf_fdie1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie1 ();
	QCPP_DONEG();
}
void ad_enf_fdie2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie2 ();
	QCPP_DONEG();
}
void ad_enf_fdie3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie3 ();
	QCPP_DONEG();
}
void ad_enf_fdie4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie4 ();
	QCPP_DONEG();
}
void ad_enf_fdie5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie5 ();
	QCPP_DONEG();
}
void ad_enf_fdie6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie6 ();
	QCPP_DONEG();
}
void ad_enf_fdie7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie7 ();
	QCPP_DONEG();
}
void ad_enf_fdie8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie8 ();
	QCPP_DONEG();
}
void ad_enf_fdie9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie9 ();
	QCPP_DONEG();
}
void ad_enf_fdie10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie10 ();
	QCPP_DONEG();
}
void ad_enf_fdie11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_fdie11 ();
	QCPP_DONEG();
}
void ad_enf_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_enf_die ();
	QCPP_DONEG();
}
void ad_monster_base_enforcer ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_base_enforcer ();
	QCPP_DONEG();
}
void ad_monster_enforcer ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_enforcer ();
	QCPP_DONEG();
}
void ad_monster_defender ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_defender ();
	QCPP_DONEG();
}
void ad_monster_eliminator ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_eliminator ();
	QCPP_DONEG();
}
} // namespace qct
