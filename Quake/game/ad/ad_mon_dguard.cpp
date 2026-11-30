// ad_mon_dguard.cpp -- the game code of QuakeC's ad/ad_mon_dguard.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dguard.h"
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
constexpr int ad_idlebusy = 3502;
constexpr int lip = 528;
constexpr int think = 44;
constexpr int ad_pain_finished = 3035;
constexpr int solid = 9;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib1sound = 3794;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_dguard.qc:84
void ad_dguard_standA1 ()
{
	QCPP_ENTERF(13870, 4);
	// void() ad_dguard_standA1 =[ $standA1, ad_dguard_standA2 ] {
	QCPP_STATE(12.0f, G->ad_dguard_standA2);
	// self.ad_idlebusy = ad_TRUE; ad_ai_stand();};
	QSETF(G->self, fld::ad_idlebusy, 556380, G->TRUE_);
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:86
void ad_dguard_standA2 ()
{
	QCPP_ENTERF(13871, 2);
	// void() ad_dguard_standA2 =[ $standA2, ad_dguard_standA3 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_dguard_standA3);
	QCPP_CALL(556385, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:87
void ad_dguard_standA3 ()
{
	QCPP_ENTERF(13872, 2);
	// void() ad_dguard_standA3 =[ $standA3, ad_dguard_standA4 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_dguard_standA4);
	QCPP_CALL(556388, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:88
void ad_dguard_standA4 ()
{
	QCPP_ENTERF(13873, 2);
	// void() ad_dguard_standA4 =[ $standA4, ad_dguard_standA5 ] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_dguard_standA5);
	QCPP_CALL(556391, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:89
void ad_dguard_standA5 ()
{
	QCPP_ENTERF(13874, 2);
	// void() ad_dguard_standA5 =[ $standA5, ad_dguard_standA6 ] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_dguard_standA6);
	QCPP_CALL(556394, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:90
void ad_dguard_standA6 ()
{
	QCPP_ENTERF(13875, 2);
	// void() ad_dguard_standA6 =[ $standA6, ad_dguard_standA7 ] {ad_ai_stand();};
	QCPP_STATE(17.0f, G->ad_dguard_standA7);
	QCPP_CALL(556397, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:91
void ad_dguard_standA7 ()
{
	QCPP_ENTERF(13876, 2);
	// void() ad_dguard_standA7 =[ $standA7, ad_dguard_standA8 ] {ad_ai_stand();};
	QCPP_STATE(18.0f, G->ad_dguard_standA8);
	QCPP_CALL(556400, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:92
void ad_dguard_standA8 ()
{
	QCPP_ENTERF(13877, 2);
	// void() ad_dguard_standA8 =[ $standA8, ad_dguard_standA9 ] {ad_ai_stand();};
	QCPP_STATE(19.0f, G->ad_dguard_standA9);
	QCPP_CALL(556403, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:93
void ad_dguard_standA9 ()
{
	QCPP_ENTERF(13878, 2);
	// void() ad_dguard_standA9 =[ $standA9, ad_dguard_standA10 ] {ad_ai_stand();};
	QCPP_STATE(20.0f, G->ad_dguard_standA10);
	QCPP_CALL(556406, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:94
void ad_dguard_standA10 ()
{
	QCPP_ENTERF(13879, 2);
	// void() ad_dguard_standA10 =[ $standA10, ad_dguard_standA11 ] {ad_ai_stand();};
	QCPP_STATE(21.0f, G->ad_dguard_standA11);
	QCPP_CALL(556409, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:95
void ad_dguard_standA11 ()
{
	QCPP_ENTERF(13880, 2);
	// void() ad_dguard_standA11 =[ $standA11, ad_dguard_standA12 ] {ad_ai_stand();};
	QCPP_STATE(22.0f, G->ad_dguard_standA12);
	QCPP_CALL(556412, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:96
void ad_dguard_standA12 ()
{
	QCPP_ENTERF(13881, 2);
	// void() ad_dguard_standA12 =[ $standA12, ad_dguard_stand1 ] {ad_ai_stand();};
	QCPP_STATE(23.0f, G->ad_dguard_stand1);
	QCPP_CALL(556415, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:99
void ad_dguard_standB1 ()
{
	QCPP_ENTERF(13882, 4);
	// void() ad_dguard_standB1 =[ $standB1, ad_dguard_standB2 ] {
	QCPP_STATE(24.0f, G->ad_dguard_standB2);
	// self.ad_idlebusy = ad_TRUE; ad_ai_stand();};
	QSETF(G->self, fld::ad_idlebusy, 556418, G->TRUE_);
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:101
void ad_dguard_standB2 ()
{
	QCPP_ENTERF(13883, 2);
	// void() ad_dguard_standB2 =[ $standB2, ad_dguard_standB3 ] {ad_ai_stand();};
	QCPP_STATE(25.0f, G->ad_dguard_standB3);
	QCPP_CALL(556423, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:102
void ad_dguard_standB3 ()
{
	QCPP_ENTERF(13884, 2);
	// void() ad_dguard_standB3 =[ $standB3, ad_dguard_standB4 ] {ad_ai_stand();};
	QCPP_STATE(26.0f, G->ad_dguard_standB4);
	QCPP_CALL(556426, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:103
void ad_dguard_standB4 ()
{
	QCPP_ENTERF(13885, 2);
	// void() ad_dguard_standB4 =[ $standB4, ad_dguard_standB5 ] {ad_ai_stand();};
	QCPP_STATE(27.0f, G->ad_dguard_standB5);
	QCPP_CALL(556429, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:104
void ad_dguard_standB5 ()
{
	QCPP_ENTERF(13886, 2);
	// void() ad_dguard_standB5 =[ $standB5, ad_dguard_standB6 ] {ad_ai_stand();};
	QCPP_STATE(28.0f, G->ad_dguard_standB6);
	QCPP_CALL(556432, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:105
void ad_dguard_standB6 ()
{
	QCPP_ENTERF(13887, 2);
	// void() ad_dguard_standB6 =[ $standB6, ad_dguard_standB7 ] {ad_ai_stand();};
	QCPP_STATE(29.0f, G->ad_dguard_standB7);
	QCPP_CALL(556435, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:106
void ad_dguard_standB7 ()
{
	QCPP_ENTERF(13888, 2);
	// void() ad_dguard_standB7 =[ $standB7, ad_dguard_standB8 ] {ad_ai_stand();};
	QCPP_STATE(30.0f, G->ad_dguard_standB8);
	QCPP_CALL(556438, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:107
void ad_dguard_standB8 ()
{
	QCPP_ENTERF(13889, 2);
	// void() ad_dguard_standB8 =[ $standB8, ad_dguard_standB9 ] {ad_ai_stand();};
	QCPP_STATE(31.0f, G->ad_dguard_standB9);
	QCPP_CALL(556441, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:108
void ad_dguard_standB9 ()
{
	QCPP_ENTERF(13890, 2);
	// void() ad_dguard_standB9 =[ $standB9, ad_dguard_standB10 ] {ad_ai_stand();};
	QCPP_STATE(32.0f, G->ad_dguard_standB10);
	QCPP_CALL(556444, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:109
void ad_dguard_standB10 ()
{
	QCPP_ENTERF(13891, 2);
	// void() ad_dguard_standB10 =[ $standB10, ad_dguard_standB11 ] {ad_ai_stand();};
	QCPP_STATE(33.0f, G->ad_dguard_standB11);
	QCPP_CALL(556447, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:110
void ad_dguard_standB11 ()
{
	QCPP_ENTERF(13892, 2);
	// void() ad_dguard_standB11 =[ $standB11, ad_dguard_standB12 ] {ad_ai_stand();};
	QCPP_STATE(34.0f, G->ad_dguard_standB12);
	QCPP_CALL(556450, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:111
void ad_dguard_standB12 ()
{
	QCPP_ENTERF(13893, 2);
	// void() ad_dguard_standB12 =[ $standB12, ad_dguard_standB13 ] {ad_ai_stand();};
	QCPP_STATE(35.0f, G->ad_dguard_standB13);
	QCPP_CALL(556453, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:112
void ad_dguard_standB13 ()
{
	QCPP_ENTERF(13894, 2);
	// void() ad_dguard_standB13 =[ $standB13, ad_dguard_standB14 ] {ad_ai_stand();};
	QCPP_STATE(36.0f, G->ad_dguard_standB14);
	QCPP_CALL(556456, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:113
void ad_dguard_standB14 ()
{
	QCPP_ENTERF(13895, 2);
	// void() ad_dguard_standB14 =[ $standB14, ad_dguard_standB15 ] {ad_ai_stand();};
	QCPP_STATE(37.0f, G->ad_dguard_standB15);
	QCPP_CALL(556459, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:114
void ad_dguard_standB15 ()
{
	QCPP_ENTERF(13896, 2);
	// void() ad_dguard_standB15 =[ $standB15, ad_dguard_standB16 ] {ad_ai_stand();};
	QCPP_STATE(38.0f, G->ad_dguard_standB16);
	QCPP_CALL(556462, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:115
void ad_dguard_standB16 ()
{
	QCPP_ENTERF(13897, 2);
	// void() ad_dguard_standB16 =[ $standB16, ad_dguard_standB17 ] {ad_ai_stand();};
	QCPP_STATE(39.0f, G->ad_dguard_standB17);
	QCPP_CALL(556465, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:116
void ad_dguard_standB17 ()
{
	QCPP_ENTERF(13898, 2);
	// void() ad_dguard_standB17 =[ $standB17, ad_dguard_standB18 ] {ad_ai_stand();};
	QCPP_STATE(40.0f, G->ad_dguard_standB18);
	QCPP_CALL(556468, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:117
void ad_dguard_standB18 ()
{
	QCPP_ENTERF(13899, 2);
	// void() ad_dguard_standB18 =[ $standB18, ad_dguard_standB19 ] {ad_ai_stand();};
	QCPP_STATE(41.0f, G->ad_dguard_standB19);
	QCPP_CALL(556471, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:118
void ad_dguard_standB19 ()
{
	QCPP_ENTERF(13900, 2);
	// void() ad_dguard_standB19 =[ $standB19, ad_dguard_standB20 ] {ad_ai_stand();};
	QCPP_STATE(42.0f, G->ad_dguard_standB20);
	QCPP_CALL(556474, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:119
void ad_dguard_standB20 ()
{
	QCPP_ENTERF(13901, 2);
	// void() ad_dguard_standB20 =[ $standB20, ad_dguard_standB21 ] {ad_ai_stand();};
	QCPP_STATE(43.0f, G->ad_dguard_standB21);
	QCPP_CALL(556477, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:120
void ad_dguard_standB21 ()
{
	QCPP_ENTERF(13902, 2);
	// void() ad_dguard_standB21 =[ $standB21, ad_dguard_standB22 ] {ad_ai_stand();};
	QCPP_STATE(44.0f, G->ad_dguard_standB22);
	QCPP_CALL(556480, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:121
void ad_dguard_standB22 ()
{
	QCPP_ENTERF(13903, 2);
	// void() ad_dguard_standB22 =[ $standB22, ad_dguard_standB23 ] {ad_ai_stand();};
	QCPP_STATE(45.0f, G->ad_dguard_standB23);
	QCPP_CALL(556483, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:122
void ad_dguard_standB23 ()
{
	QCPP_ENTERF(13904, 2);
	// void() ad_dguard_standB23 =[ $standB23, ad_dguard_standB24 ] {ad_ai_stand();};
	QCPP_STATE(46.0f, G->ad_dguard_standB24);
	QCPP_CALL(556486, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:123
void ad_dguard_standB24 ()
{
	QCPP_ENTERF(13905, 2);
	// void() ad_dguard_standB24 =[ $standB24, ad_dguard_stand1 ] {ad_ai_stand();};
	QCPP_STATE(47.0f, G->ad_dguard_stand1);
	QCPP_CALL(556489, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:126
void ad_dguard_standC1 ()
{
	QCPP_ENTERF(13906, 4);
	// void() ad_dguard_standC1 =[ $standC1, ad_dguard_standC2 ] {
	QCPP_STATE(48.0f, G->ad_dguard_standC2);
	// self.ad_idlebusy = ad_TRUE; ad_ai_stand();};
	QSETF(G->self, fld::ad_idlebusy, 556492, G->TRUE_);
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:128
void ad_dguard_standC2 ()
{
	QCPP_ENTERF(13907, 2);
	// void() ad_dguard_standC2 =[ $standC2, ad_dguard_standC3 ] {ad_ai_stand();};
	QCPP_STATE(49.0f, G->ad_dguard_standC3);
	QCPP_CALL(556497, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:129
void ad_dguard_standC3 ()
{
	QCPP_ENTERF(13908, 2);
	// void() ad_dguard_standC3 =[ $standC3, ad_dguard_standC4 ] {ad_ai_stand();};
	QCPP_STATE(50.0f, G->ad_dguard_standC4);
	QCPP_CALL(556500, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:130
void ad_dguard_standC4 ()
{
	QCPP_ENTERF(13909, 2);
	// void() ad_dguard_standC4 =[ $standC4, ad_dguard_standC5 ] {ad_ai_stand();};
	QCPP_STATE(51.0f, G->ad_dguard_standC5);
	QCPP_CALL(556503, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:131
void ad_dguard_standC5 ()
{
	QCPP_ENTERF(13910, 2);
	// void() ad_dguard_standC5 =[ $standC5, ad_dguard_standC6 ] {ad_ai_stand();};
	QCPP_STATE(52.0f, G->ad_dguard_standC6);
	QCPP_CALL(556506, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:132
void ad_dguard_standC6 ()
{
	QCPP_ENTERF(13911, 2);
	// void() ad_dguard_standC6 =[ $standC6, ad_dguard_standC7 ] {ad_ai_stand();};
	QCPP_STATE(53.0f, G->ad_dguard_standC7);
	QCPP_CALL(556509, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:133
void ad_dguard_standC7 ()
{
	QCPP_ENTERF(13912, 2);
	// void() ad_dguard_standC7 =[ $standC7, ad_dguard_standC8 ] {ad_ai_stand();};
	QCPP_STATE(54.0f, G->ad_dguard_standC8);
	QCPP_CALL(556512, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:134
void ad_dguard_standC8 ()
{
	QCPP_ENTERF(13913, 2);
	// void() ad_dguard_standC8 =[ $standC8, ad_dguard_standC9 ] {ad_ai_stand();};
	QCPP_STATE(55.0f, G->ad_dguard_standC9);
	QCPP_CALL(556515, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:135
void ad_dguard_standC9 ()
{
	QCPP_ENTERF(13914, 2);
	// void() ad_dguard_standC9 =[ $standC9, ad_dguard_standC10 ] {ad_ai_stand();};
	QCPP_STATE(56.0f, G->ad_dguard_standC10);
	QCPP_CALL(556518, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:136
void ad_dguard_standC10 ()
{
	QCPP_ENTERF(13915, 2);
	// void() ad_dguard_standC10 =[ $standC10, ad_dguard_standC11 ] {ad_ai_stand();};
	QCPP_STATE(57.0f, G->ad_dguard_standC11);
	QCPP_CALL(556521, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:137
void ad_dguard_standC11 ()
{
	QCPP_ENTERF(13916, 2);
	// void() ad_dguard_standC11 =[ $standC11, ad_dguard_standC12 ] {ad_ai_stand();};
	QCPP_STATE(58.0f, G->ad_dguard_standC12);
	QCPP_CALL(556524, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:138
void ad_dguard_standC12 ()
{
	QCPP_ENTERF(13917, 2);
	// void() ad_dguard_standC12 =[ $standC12, ad_dguard_standC13 ] {ad_ai_stand();};
	QCPP_STATE(59.0f, G->ad_dguard_standC13);
	QCPP_CALL(556527, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:139
void ad_dguard_standC13 ()
{
	QCPP_ENTERF(13918, 2);
	// void() ad_dguard_standC13 =[ $standC13, ad_dguard_standC14 ] {ad_ai_stand();};
	QCPP_STATE(60.0f, G->ad_dguard_standC14);
	QCPP_CALL(556530, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:140
void ad_dguard_standC14 ()
{
	QCPP_ENTERF(13919, 2);
	// void() ad_dguard_standC14 =[ $standC14, ad_dguard_standC15 ] {ad_ai_stand();};
	QCPP_STATE(61.0f, G->ad_dguard_standC15);
	QCPP_CALL(556533, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:141
void ad_dguard_standC15 ()
{
	QCPP_ENTERF(13920, 2);
	// void() ad_dguard_standC15 =[ $standC15, ad_dguard_standC16 ] {ad_ai_stand();};
	QCPP_STATE(62.0f, G->ad_dguard_standC16);
	QCPP_CALL(556536, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:142
void ad_dguard_standC16 ()
{
	QCPP_ENTERF(13921, 2);
	// void() ad_dguard_standC16 =[ $standC16, ad_dguard_standC17 ] {ad_ai_stand();};
	QCPP_STATE(63.0f, G->ad_dguard_standC17);
	QCPP_CALL(556539, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:143
void ad_dguard_standC17 ()
{
	QCPP_ENTERF(13922, 2);
	// void() ad_dguard_standC17 =[ $standC17, ad_dguard_standC18 ] {ad_ai_stand();};
	QCPP_STATE(64.0f, G->ad_dguard_standC18);
	QCPP_CALL(556542, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:144
void ad_dguard_standC18 ()
{
	QCPP_ENTERF(13923, 2);
	// void() ad_dguard_standC18 =[ $standC18, ad_dguard_standC19 ] {ad_ai_stand();};
	QCPP_STATE(65.0f, G->ad_dguard_standC19);
	QCPP_CALL(556545, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:145
void ad_dguard_standC19 ()
{
	QCPP_ENTERF(13924, 2);
	// void() ad_dguard_standC19 =[ $standC19, ad_dguard_standC20 ] {ad_ai_stand();};
	QCPP_STATE(66.0f, G->ad_dguard_standC20);
	QCPP_CALL(556548, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:146
void ad_dguard_standC20 ()
{
	QCPP_ENTERF(13925, 2);
	// void() ad_dguard_standC20 =[ $standC20, ad_dguard_standC21 ] {ad_ai_stand();};
	QCPP_STATE(67.0f, G->ad_dguard_standC21);
	QCPP_CALL(556551, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:147
void ad_dguard_standC21 ()
{
	QCPP_ENTERF(13926, 2);
	// void() ad_dguard_standC21 =[ $standC21, ad_dguard_standC22 ] {ad_ai_stand();};
	QCPP_STATE(68.0f, G->ad_dguard_standC22);
	QCPP_CALL(556554, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:148
void ad_dguard_standC22 ()
{
	QCPP_ENTERF(13927, 2);
	// void() ad_dguard_standC22 =[ $standC22, ad_dguard_standC23 ] {ad_ai_stand();};
	QCPP_STATE(69.0f, G->ad_dguard_standC23);
	QCPP_CALL(556557, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:149
void ad_dguard_standC23 ()
{
	QCPP_ENTERF(13928, 2);
	// void() ad_dguard_standC23 =[ $standC23, ad_dguard_standC24 ] {ad_ai_stand();};
	QCPP_STATE(70.0f, G->ad_dguard_standC24);
	QCPP_CALL(556560, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:150
void ad_dguard_standC24 ()
{
	QCPP_ENTERF(13929, 2);
	// void() ad_dguard_standC24 =[ $standC24, ad_dguard_stand1 ] {ad_ai_stand();};
	QCPP_STATE(71.0f, G->ad_dguard_stand1);
	QCPP_CALL(556563, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:153
void ad_dguard_standD1 ()
{
	QCPP_ENTERF(13930, 4);
	// void() ad_dguard_standD1 =[ $standD1, ad_dguard_standD2 ] {
	QCPP_STATE(72.0f, G->ad_dguard_standD2);
	// self.ad_idlebusy = ad_TRUE; ad_ai_stand();};
	QSETF(G->self, fld::ad_idlebusy, 556566, G->TRUE_);
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:155
void ad_dguard_standD2 ()
{
	QCPP_ENTERF(13931, 2);
	// void() ad_dguard_standD2 =[ $standD2, ad_dguard_standD3 ] {ad_ai_stand();};
	QCPP_STATE(73.0f, G->ad_dguard_standD3);
	QCPP_CALL(556571, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:156
void ad_dguard_standD3 ()
{
	QCPP_ENTERF(13932, 2);
	// void() ad_dguard_standD3 =[ $standD3, ad_dguard_standD4 ] {ad_ai_stand();};
	QCPP_STATE(74.0f, G->ad_dguard_standD4);
	QCPP_CALL(556574, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:157
void ad_dguard_standD4 ()
{
	QCPP_ENTERF(13933, 2);
	// void() ad_dguard_standD4 =[ $standD4, ad_dguard_standD5 ] {ad_ai_stand();};
	QCPP_STATE(75.0f, G->ad_dguard_standD5);
	QCPP_CALL(556577, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:158
void ad_dguard_standD5 ()
{
	QCPP_ENTERF(13934, 2);
	// void() ad_dguard_standD5 =[ $standD5, ad_dguard_standD6 ] {ad_ai_stand();};
	QCPP_STATE(76.0f, G->ad_dguard_standD6);
	QCPP_CALL(556580, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:159
void ad_dguard_standD6 ()
{
	QCPP_ENTERF(13935, 2);
	// void() ad_dguard_standD6 =[ $standD6, ad_dguard_standD7 ] {ad_ai_stand();};
	QCPP_STATE(77.0f, G->ad_dguard_standD7);
	QCPP_CALL(556583, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:160
void ad_dguard_standD7 ()
{
	QCPP_ENTERF(13936, 2);
	// void() ad_dguard_standD7 =[ $standD7, ad_dguard_standD8 ] {ad_ai_stand();};
	QCPP_STATE(78.0f, G->ad_dguard_standD8);
	QCPP_CALL(556586, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:161
void ad_dguard_standD8 ()
{
	QCPP_ENTERF(13937, 2);
	// void() ad_dguard_standD8 =[ $standD8, ad_dguard_standD9 ] {ad_ai_stand();};
	QCPP_STATE(79.0f, G->ad_dguard_standD9);
	QCPP_CALL(556589, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:162
void ad_dguard_standD9 ()
{
	QCPP_ENTERF(13938, 2);
	// void() ad_dguard_standD9 =[ $standD9, ad_dguard_standD10 ] {ad_ai_stand();};
	QCPP_STATE(80.0f, G->ad_dguard_standD10);
	QCPP_CALL(556592, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:163
void ad_dguard_standD10 ()
{
	QCPP_ENTERF(13939, 2);
	// void() ad_dguard_standD10 =[ $standD10, ad_dguard_standD11 ] {ad_ai_stand();};
	QCPP_STATE(81.0f, G->ad_dguard_standD11);
	QCPP_CALL(556595, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:164
void ad_dguard_standD11 ()
{
	QCPP_ENTERF(13940, 2);
	// void() ad_dguard_standD11 =[ $standD11, ad_dguard_standD12 ] {ad_ai_stand();};
	QCPP_STATE(82.0f, G->ad_dguard_standD12);
	QCPP_CALL(556598, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:165
void ad_dguard_standD12 ()
{
	QCPP_ENTERF(13941, 2);
	// void() ad_dguard_standD12 =[ $standD12, ad_dguard_standD13 ] {ad_ai_stand();};
	QCPP_STATE(83.0f, G->ad_dguard_standD13);
	QCPP_CALL(556601, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:166
void ad_dguard_standD13 ()
{
	QCPP_ENTERF(13942, 2);
	// void() ad_dguard_standD13 =[ $standD13, ad_dguard_standD14 ] {ad_ai_stand();};
	QCPP_STATE(84.0f, G->ad_dguard_standD14);
	QCPP_CALL(556604, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:167
void ad_dguard_standD14 ()
{
	QCPP_ENTERF(13943, 2);
	// void() ad_dguard_standD14 =[ $standD14, ad_dguard_standD15 ] {ad_ai_stand();};
	QCPP_STATE(85.0f, G->ad_dguard_standD15);
	QCPP_CALL(556607, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:168
void ad_dguard_standD15 ()
{
	QCPP_ENTERF(13944, 2);
	// void() ad_dguard_standD15 =[ $standD15, ad_dguard_standD16 ] {ad_ai_stand();};
	QCPP_STATE(86.0f, G->ad_dguard_standD16);
	QCPP_CALL(556610, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:169
void ad_dguard_standD16 ()
{
	QCPP_ENTERF(13945, 2);
	// void() ad_dguard_standD16 =[ $standD16, ad_dguard_standD17 ] {ad_ai_stand();};
	QCPP_STATE(87.0f, G->ad_dguard_standD17);
	QCPP_CALL(556613, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:170
void ad_dguard_standD17 ()
{
	QCPP_ENTERF(13946, 2);
	// void() ad_dguard_standD17 =[ $standD17, ad_dguard_standD18 ] {ad_ai_stand();};
	QCPP_STATE(88.0f, G->ad_dguard_standD18);
	QCPP_CALL(556616, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:171
void ad_dguard_standD18 ()
{
	QCPP_ENTERF(13947, 2);
	// void() ad_dguard_standD18 =[ $standD18, ad_dguard_standD19 ] {ad_ai_stand();};
	QCPP_STATE(89.0f, G->ad_dguard_standD19);
	QCPP_CALL(556619, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:172
void ad_dguard_standD19 ()
{
	QCPP_ENTERF(13948, 2);
	// void() ad_dguard_standD19 =[ $standD19, ad_dguard_standD20 ] {ad_ai_stand();};
	QCPP_STATE(90.0f, G->ad_dguard_standD20);
	QCPP_CALL(556622, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:173
void ad_dguard_standD20 ()
{
	QCPP_ENTERF(13949, 2);
	// void() ad_dguard_standD20 =[ $standD20, ad_dguard_standD21 ] {ad_ai_stand();};
	QCPP_STATE(91.0f, G->ad_dguard_standD21);
	QCPP_CALL(556625, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:174
void ad_dguard_standD21 ()
{
	QCPP_ENTERF(13950, 2);
	// void() ad_dguard_standD21 =[ $standD21, ad_dguard_standD22 ] {ad_ai_stand();};
	QCPP_STATE(92.0f, G->ad_dguard_standD22);
	QCPP_CALL(556628, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:175
void ad_dguard_standD22 ()
{
	QCPP_ENTERF(13951, 2);
	// void() ad_dguard_standD22 =[ $standD22, ad_dguard_standD23 ] {ad_ai_stand();};
	QCPP_STATE(93.0f, G->ad_dguard_standD23);
	QCPP_CALL(556631, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:176
void ad_dguard_standD23 ()
{
	QCPP_ENTERF(13952, 2);
	// void() ad_dguard_standD23 =[ $standD23, ad_dguard_stand1 ] {ad_ai_stand();};
	QCPP_STATE(94.0f, G->ad_dguard_stand1);
	QCPP_CALL(556634, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:179
void ad_dguard_stand1 ()
{
	QCPP_ENTERF(13953, 2);
	// void() ad_dguard_stand1 =[ $stand1, ad_dguard_stand2 ] {ad_monster_idle_sound();
	QCPP_STATE(0.0f, G->ad_dguard_stand2);
	qc::ad_monster_idle_sound();
	// self.ad_idlebusy = ad_FALSE; ad_ai_stand();};
	QSETF(G->self, fld::ad_idlebusy, 556638, 0.0f);
	qc::ad_ai_stand();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:181
void ad_dguard_stand2 ()
{
	QCPP_ENTERF(13954, 2);
	// void() ad_dguard_stand2 =[ $stand2, ad_dguard_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_dguard_stand3);
	QCPP_CALL(556643, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:182
void ad_dguard_stand3 ()
{
	QCPP_ENTERF(13955, 2);
	// void() ad_dguard_stand3 =[ $stand3, ad_dguard_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_dguard_stand4);
	QCPP_CALL(556646, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:183
void ad_dguard_stand4 ()
{
	QCPP_ENTERF(13956, 2);
	// void() ad_dguard_stand4 =[ $stand4, ad_dguard_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_dguard_stand5);
	QCPP_CALL(556649, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:184
void ad_dguard_stand5 ()
{
	QCPP_ENTERF(13957, 2);
	// void() ad_dguard_stand5 =[ $stand5, ad_dguard_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_dguard_stand6);
	QCPP_CALL(556652, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:185
void ad_dguard_stand6 ()
{
	QCPP_ENTERF(13958, 2);
	// void() ad_dguard_stand6 =[ $stand6, ad_dguard_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_dguard_stand7);
	QCPP_CALL(556655, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:186
void ad_dguard_stand7 ()
{
	QCPP_ENTERF(13959, 2);
	// void() ad_dguard_stand7 =[ $stand7, ad_dguard_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_dguard_stand8);
	QCPP_CALL(556658, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:187
void ad_dguard_stand8 ()
{
	QCPP_ENTERF(13960, 2);
	// void() ad_dguard_stand8 =[ $stand8, ad_dguard_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_dguard_stand9);
	QCPP_CALL(556661, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:188
void ad_dguard_stand9 ()
{
	QCPP_ENTERF(13961, 2);
	// void() ad_dguard_stand9 =[ $stand9, ad_dguard_stand10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_dguard_stand10);
	QCPP_CALL(556664, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:189
void ad_dguard_stand10 ()
{
	QCPP_ENTERF(13962, 2);
	// void() ad_dguard_stand10 =[ $stand10, ad_dguard_stand11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_dguard_stand11);
	QCPP_CALL(556667, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:190
void ad_dguard_stand11 ()
{
	QCPP_ENTERF(13963, 2);
	// void() ad_dguard_stand11 =[ $stand11, ad_dguard_stand12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_dguard_stand12);
	QCPP_CALL(556670, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:191
void ad_dguard_stand12 ()
{
	QCPP_ENTERF(13964, 2);
	// void() ad_dguard_stand12 =[ $stand12, ad_dguard_stand1 ] {
	QCPP_STATE(11.0f, G->ad_dguard_stand1);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 556677, F(OFS_RETURN));
		// if (self.lip < 0.2) self.think = ad_dguard_standD1;   // Poke the ground
		if (E(G->self)->lip < 0.200000003f)
		{
			QSETI(G->self, fld::think, 556682, G->ad_dguard_standD1);
			// else if (self.lip < 0.4) self.think = ad_dguard_standC1; // Look at weapon
		}
		else if (E(G->self)->lip < 0.400000006f)
		{
			QSETI(G->self, fld::think, 556688, G->ad_dguard_standC1);
			// else if (self.lip < 0.7) self.think = ad_dguard_standA1; // Shoulder hunch
		}
		else if (E(G->self)->lip < 0.699999988f)
		{
			QSETI(G->self, fld::think, 556694, G->ad_dguard_standA1);
			// else self.think = ad_dguard_standB1;           // Look around
		}
		else
		{
			QSETI(G->self, fld::think, 556697, G->ad_dguard_standB1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:203
void ad_dguard_walk1 ()
{
	QCPP_ENTERF(13965, 3);
	// void() ad_dguard_walk1 =[ $walk1,  ad_dguard_walk2 ] { ad_monster_footstep(ad_FALSE);
	QCPP_STATE(95.0f, G->ad_dguard_walk2);
	qc::ad_monster_footstep(G->cVR_OffHand);
	// self.ad_idlebusy = ad_FALSE; ad_monster_idle_sound(); ad_ai_walk(2);};
	QSETF(G->self, fld::ad_idlebusy, 556704, 0.0f);
	qc::ad_monster_idle_sound();
	qc::ad_ai_walk(2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:205
void ad_dguard_walk2 ()
{
	QCPP_ENTERF(13966, 3);
	// void() ad_dguard_walk2 =[ $walk2,  ad_dguard_walk3 ] {ad_ai_walk(5);};
	QCPP_STATE(96.0f, G->ad_dguard_walk3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(556712, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:206
void ad_dguard_walk3 ()
{
	QCPP_ENTERF(13967, 3);
	// void() ad_dguard_walk3 =[ $walk3,  ad_dguard_walk4 ] {ad_ai_walk(5);};
	QCPP_STATE(97.0f, G->ad_dguard_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(556716, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:207
void ad_dguard_walk4 ()
{
	QCPP_ENTERF(13968, 3);
	// void() ad_dguard_walk4 =[ $walk4,  ad_dguard_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(98.0f, G->ad_dguard_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(556720, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:208
void ad_dguard_walk5 ()
{
	QCPP_ENTERF(13969, 3);
	// void() ad_dguard_walk5 =[ $walk5,  ad_dguard_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(99.0f, G->ad_dguard_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(556724, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:209
void ad_dguard_walk6 ()
{
	QCPP_ENTERF(13970, 3);
	// void() ad_dguard_walk6 =[ $walk6,  ad_dguard_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(100.0f, G->ad_dguard_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(556728, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:210
void ad_dguard_walk7 ()
{
	QCPP_ENTERF(13971, 3);
	// void() ad_dguard_walk7 =[ $walk7,  ad_dguard_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(101.0f, G->ad_dguard_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(556732, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:211
void ad_dguard_walk8 ()
{
	QCPP_ENTERF(13972, 3);
	// void() ad_dguard_walk8 =[ $walk8,  ad_dguard_walk9 ] {ad_ai_walk(3); ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(102.0f, G->ad_dguard_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(556736, 1, qct::ad_ai_walk);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556738, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:212
void ad_dguard_walk9 ()
{
	QCPP_ENTERF(13973, 3);
	// void() ad_dguard_walk9 =[ $walk9,  ad_dguard_walk10 ] {ad_ai_walk(3);};
	QCPP_STATE(103.0f, G->ad_dguard_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(556742, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:213
void ad_dguard_walk10 ()
{
	QCPP_ENTERF(13974, 3);
	// void() ad_dguard_walk10 =[ $walk10, ad_dguard_walk11 ] {ad_ai_walk(4);};
	QCPP_STATE(104.0f, G->ad_dguard_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(556746, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:214
void ad_dguard_walk11 ()
{
	QCPP_ENTERF(13975, 3);
	// void() ad_dguard_walk11 =[ $walk11, ad_dguard_walk12 ] {ad_ai_walk(3);};
	QCPP_STATE(105.0f, G->ad_dguard_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(556750, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:215
void ad_dguard_walk12 ()
{
	QCPP_ENTERF(13976, 3);
	// void() ad_dguard_walk12 =[ $walk12, ad_dguard_walk13 ] {ad_ai_walk(4);};
	QCPP_STATE(106.0f, G->ad_dguard_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(556754, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:216
void ad_dguard_walk13 ()
{
	QCPP_ENTERF(13977, 3);
	// void() ad_dguard_walk13 =[ $walk13, ad_dguard_walk14 ] {ad_ai_walk(6);};
	QCPP_STATE(107.0f, G->ad_dguard_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(556758, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:217
void ad_dguard_walk14 ()
{
	QCPP_ENTERF(13978, 3);
	// void() ad_dguard_walk14 =[ $walk14, ad_dguard_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(108.0f, G->ad_dguard_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(556762, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:223
void ad_dguard_run1 ()
{
	QCPP_ENTERF(13979, 4);
	// void() ad_dguard_run1 =[ $run1, ad_dguard_run2 ] {
	QCPP_STATE(109.0f, G->ad_dguard_run2);
	// self.ad_idlebusy = ad_FALSE; ad_monster_idle_sound(); ad_ai_run (20); };
	QSETF(G->self, fld::ad_idlebusy, 556765, 0.0f);
	qc::ad_monster_idle_sound();
	qc::ad_ai_run(20.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:225
void ad_dguard_run2 ()
{
	QCPP_ENTERF(13980, 3);
	// void() ad_dguard_run2 =[ $run2, ad_dguard_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(24);};
	QCPP_STATE(110.0f, G->ad_dguard_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556773, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(556775, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:226
void ad_dguard_run3 ()
{
	QCPP_ENTERF(13981, 3);
	// void() ad_dguard_run3 =[ $run3, ad_dguard_run4 ] {ad_ai_run(12);};
	QCPP_STATE(111.0f, G->ad_dguard_run4);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(556779, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:227
void ad_dguard_run4 ()
{
	QCPP_ENTERF(13982, 3);
	// void() ad_dguard_run4 =[ $run4, ad_dguard_run5 ] {ad_ai_run(20);};
	QCPP_STATE(112.0f, G->ad_dguard_run5);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(556783, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:228
void ad_dguard_run5 ()
{
	QCPP_ENTERF(13983, 3);
	// void() ad_dguard_run5 =[ $run5, ad_dguard_run6 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(24);};
	QCPP_STATE(113.0f, G->ad_dguard_run6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556787, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(556789, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:229
void ad_dguard_run6 ()
{
	QCPP_ENTERF(13984, 3);
	// void() ad_dguard_run6 =[ $run6, ad_dguard_run1 ] {ad_ai_run(12);};
	QCPP_STATE(114.0f, G->ad_dguard_run1);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(556793, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:235
void ad_dguard_runatk1 ()
{
	QCPP_ENTERF(13985, 3);
	// void() ad_dguard_runatk1 =[ $slice2, ad_dguard_runatk2 ] {ad_ai_charge(20);};
	QCPP_STATE(116.0f, G->ad_dguard_runatk2);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(556797, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:236
void ad_dguard_runatk2 ()
{
	QCPP_ENTERF(13986, 2);
	// void() ad_dguard_runatk2 =[ $slice3, ad_dguard_runatk3 ] {ad_ai_charge_side();};
	QCPP_STATE(117.0f, G->ad_dguard_runatk3);
	QCPP_CALL(556800, 0, qct::ad_ai_charge_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:237
void ad_dguard_runatk3 ()
{
	QCPP_ENTERF(13987, 3);
	// void() ad_dguard_runatk3 =[ $slice4, ad_dguard_runatk4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge_side();};
	QCPP_STATE(118.0f, G->ad_dguard_runatk4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556804, 1, qct::ad_monster_footstep);
	QCPP_CALL(556805, 0, qct::ad_ai_charge_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:238
void ad_dguard_runatk4 ()
{
	QCPP_ENTERF(13988, 2);
	// void() ad_dguard_runatk4 =[ $slice5, ad_dguard_runatk5 ] {ad_ai_charge_side(); ad_dguard_sword_sound();};
	QCPP_STATE(119.0f, G->ad_dguard_runatk5);
	QCPP_CALL(556808, 0, qct::ad_ai_charge_side);
	QCPP_CALL(556809, 0, qct::ad_dguard_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:239
void ad_dguard_runatk5 ()
{
	QCPP_ENTERF(13989, 3);
	// void() ad_dguard_runatk5 =[ $slice7, ad_dguard_runatk6 ] {ad_monster_footstep(ad_FALSE); ad_ai_melee_side();};
	QCPP_STATE(121.0f, G->ad_dguard_runatk6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556813, 1, qct::ad_monster_footstep);
	QCPP_CALL(556814, 0, qct::ad_ai_melee_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:240
void ad_dguard_runatk6 ()
{
	QCPP_ENTERF(13990, 2);
	// void() ad_dguard_runatk6 =[ $slice8, ad_dguard_runatk7 ] {ad_ai_melee_side();};
	QCPP_STATE(122.0f, G->ad_dguard_runatk7);
	QCPP_CALL(556817, 0, qct::ad_ai_melee_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:241
void ad_dguard_runatk7 ()
{
	QCPP_ENTERF(13991, 2);
	// void() ad_dguard_runatk7 =[ $slice9, ad_dguard_runatk8 ] {ad_ai_melee_side();};
	QCPP_STATE(123.0f, G->ad_dguard_runatk8);
	QCPP_CALL(556820, 0, qct::ad_ai_melee_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:242
void ad_dguard_runatk8 ()
{
	QCPP_ENTERF(13992, 3);
	// void() ad_dguard_runatk8 =[ $slice10, ad_dguard_runatk9 ] {ad_monster_footstep(ad_FALSE); ad_ai_melee_side();};
	QCPP_STATE(124.0f, G->ad_dguard_runatk9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556824, 1, qct::ad_monster_footstep);
	QCPP_CALL(556825, 0, qct::ad_ai_melee_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:243
void ad_dguard_runatk9 ()
{
	QCPP_ENTERF(13993, 2);
	// void() ad_dguard_runatk9 =[ $slice11, ad_dguard_runatk10 ] {ad_ai_melee_side();};
	QCPP_STATE(125.0f, G->ad_dguard_runatk10);
	QCPP_CALL(556828, 0, qct::ad_ai_melee_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:244
void ad_dguard_runatk10 ()
{
	QCPP_ENTERF(13994, 3);
	// void() ad_dguard_runatk10 =[ $slice13, ad_dguard_runatk11 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge_side();};
	QCPP_STATE(127.0f, G->ad_dguard_runatk11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556832, 1, qct::ad_monster_footstep);
	QCPP_CALL(556833, 0, qct::ad_ai_charge_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:245
void ad_dguard_runatk11 ()
{
	QCPP_ENTERF(13995, 3);
	// void() ad_dguard_runatk11 =[ $slice14, ad_dguard_run1 ] {ad_ai_charge(10);};
	QCPP_STATE(128.0f, G->ad_dguard_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(556837, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:251
void ad_dguard_runatkB1 ()
{
	QCPP_ENTERF(13996, 3);
	// void() ad_dguard_runatkB1 =[ $char_a2,  ad_dguard_runatkB2 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_dguard_sword_sound();};
	QCPP_STATE(184.0f, G->ad_dguard_runatkB2);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556841, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(556843, 1, qct::ad_ai_charge);
	QCPP_CALL(556844, 0, qct::ad_dguard_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:252
void ad_dguard_runatkB2 ()
{
	QCPP_ENTERF(13997, 2);
	// void() ad_dguard_runatkB2 =[ $char_a3, ad_dguard_runatkB3 ] {ad_ai_charge_side();};
	QCPP_STATE(185.0f, G->ad_dguard_runatkB3);
	QCPP_CALL(556847, 0, qct::ad_ai_charge_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:253
void ad_dguard_runatkB3 ()
{
	QCPP_ENTERF(13998, 2);
	// void() ad_dguard_runatkB3 =[ $char_a4, ad_dguard_runatkB4 ] {ad_ai_charge_side();};
	QCPP_STATE(186.0f, G->ad_dguard_runatkB4);
	QCPP_CALL(556850, 0, qct::ad_ai_charge_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:254
void ad_dguard_runatkB4 ()
{
	QCPP_ENTERF(13999, 3);
	// void() ad_dguard_runatkB4 =[ $char_a5, ad_dguard_runatkB5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge_side();};
	QCPP_STATE(187.0f, G->ad_dguard_runatkB5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556854, 1, qct::ad_monster_footstep);
	QCPP_CALL(556855, 0, qct::ad_ai_charge_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:255
void ad_dguard_runatkB5 ()
{
	QCPP_ENTERF(14000, 2);
	// void() ad_dguard_runatkB5 =[ $char_a6, ad_dguard_runatkB6 ] {ad_ai_melee_side();};
	QCPP_STATE(188.0f, G->ad_dguard_runatkB6);
	QCPP_CALL(556858, 0, qct::ad_ai_melee_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:256
void ad_dguard_runatkB6 ()
{
	QCPP_ENTERF(14001, 2);
	// void() ad_dguard_runatkB6 =[ $char_a7, ad_dguard_runatkB7 ] {ad_ai_melee_side(); ad_dguard_sword_sound();};
	QCPP_STATE(189.0f, G->ad_dguard_runatkB7);
	QCPP_CALL(556861, 0, qct::ad_ai_melee_side);
	QCPP_CALL(556862, 0, qct::ad_dguard_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:257
void ad_dguard_runatkB7 ()
{
	QCPP_ENTERF(14002, 3);
	// void() ad_dguard_runatkB7 =[ $char_a8, ad_dguard_runatkB8 ] {ad_monster_footstep(ad_FALSE); ad_ai_melee_side();};
	QCPP_STATE(190.0f, G->ad_dguard_runatkB8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556866, 1, qct::ad_monster_footstep);
	QCPP_CALL(556867, 0, qct::ad_ai_melee_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:258
void ad_dguard_runatkB8 ()
{
	QCPP_ENTERF(14003, 2);
	// void() ad_dguard_runatkB8 =[ $char_a9, ad_dguard_runatkB9 ] {ad_ai_melee_side();};
	QCPP_STATE(191.0f, G->ad_dguard_runatkB9);
	QCPP_CALL(556870, 0, qct::ad_ai_melee_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:259
void ad_dguard_runatkB9 ()
{
	QCPP_ENTERF(14004, 2);
	// void() ad_dguard_runatkB9 =[ $char_a10, ad_dguard_runatkB10 ] {ad_ai_melee_side();};
	QCPP_STATE(192.0f, G->ad_dguard_runatkB10);
	QCPP_CALL(556873, 0, qct::ad_ai_melee_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:260
void ad_dguard_runatkB10 ()
{
	QCPP_ENTERF(14005, 3);
	// void() ad_dguard_runatkB10=[ $char_a11, ad_dguard_runatkB11 ] {ad_monster_footstep(ad_FALSE); ad_ai_melee_side();};
	QCPP_STATE(193.0f, G->ad_dguard_runatkB11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556877, 1, qct::ad_monster_footstep);
	QCPP_CALL(556878, 0, qct::ad_ai_melee_side);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:261
void ad_dguard_runatkB11 ()
{
	QCPP_ENTERF(14006, 3);
	// void() ad_dguard_runatkB11=[ $char_a12, ad_dguard_run1 ] {ad_ai_charge(10);};
	QCPP_STATE(194.0f, G->ad_dguard_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(556882, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:267
void ad_dguard_atk1 ()
{
	QCPP_ENTERF(14007, 3);
	// void() ad_dguard_atk1 =[ $smash2,  ad_dguard_atk2 ] {ad_ai_charge(0);};
	QCPP_STATE(131.0f, G->ad_dguard_atk2);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(556886, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:268
void ad_dguard_atk2 ()
{
	QCPP_ENTERF(14008, 3);
	// void() ad_dguard_atk2 =[ $smash3,  ad_dguard_atk3 ] {ad_ai_charge(7);};
	QCPP_STATE(132.0f, G->ad_dguard_atk3);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(556890, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:269
void ad_dguard_atk3 ()
{
	QCPP_ENTERF(14009, 3);
	// void() ad_dguard_atk3 =[ $smash4,  ad_dguard_atk4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4);};
	QCPP_STATE(133.0f, G->ad_dguard_atk4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556894, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(556896, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:270
void ad_dguard_atk4 ()
{
	QCPP_ENTERF(14010, 3);
	// void() ad_dguard_atk4 =[ $smash5,  ad_dguard_atk5 ] {ad_ai_charge(0);};
	QCPP_STATE(134.0f, G->ad_dguard_atk5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(556900, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:271
void ad_dguard_atk5 ()
{
	QCPP_ENTERF(14011, 3);
	// void() ad_dguard_atk5 =[ $smash6,  ad_dguard_atk6 ] {ad_ai_charge(3);};
	QCPP_STATE(135.0f, G->ad_dguard_atk6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(556904, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:272
void ad_dguard_atk6 ()
{
	QCPP_ENTERF(14012, 3);
	// void() ad_dguard_atk6 =[ $smash7,  ad_dguard_atk7 ] {ad_ai_charge(4); ad_ai_melee(); ad_dguard_sword_sound();};
	QCPP_STATE(136.0f, G->ad_dguard_atk7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(556908, 1, qct::ad_ai_charge);
	QCPP_CALL(556909, 0, qct::ad_ai_melee);
	QCPP_CALL(556910, 0, qct::ad_dguard_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:273
void ad_dguard_atk7 ()
{
	QCPP_ENTERF(14013, 3);
	// void() ad_dguard_atk7 =[ $smash8,  ad_dguard_atk8 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(1); ad_ai_melee();};
	QCPP_STATE(137.0f, G->ad_dguard_atk8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556914, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(556916, 1, qct::ad_ai_charge);
	QCPP_CALL(556917, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:274
void ad_dguard_atk8 ()
{
	QCPP_ENTERF(14014, 3);
	// void() ad_dguard_atk8 =[ $smash9,  ad_dguard_atk9 ] {ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(138.0f, G->ad_dguard_atk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(556921, 1, qct::ad_ai_charge);
	QCPP_CALL(556922, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:275
void ad_dguard_atk9 ()
{
	QCPP_ENTERF(14015, 3);
	// void() ad_dguard_atk9 =[ $smash10,  ad_dguard_atk10] {ad_ai_charge(1);};
	QCPP_STATE(139.0f, G->ad_dguard_atk10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(556926, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:276
void ad_dguard_atk10 ()
{
	QCPP_ENTERF(14016, 3);
	// void() ad_dguard_atk10=[ $smash12,  ad_dguard_atk11] {ad_ai_charge(1);};
	QCPP_STATE(141.0f, G->ad_dguard_atk11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(556930, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:277
void ad_dguard_atk11 ()
{
	QCPP_ENTERF(14017, 3);
	// void() ad_dguard_atk11=[ $smash13,  ad_dguard_run1 ] {ad_ai_charge(5);};
	QCPP_STATE(142.0f, G->ad_dguard_run1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(556934, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:282
void ad_dguard_atkB1 ()
{
	QCPP_ENTERF(14018, 3);
	// void() ad_dguard_atkB1 =[ $w_attack2,  ad_dguard_atkB2 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(0);};
	QCPP_STATE(146.0f, G->ad_dguard_atkB2);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556938, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(556940, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:283
void ad_dguard_atkB2 ()
{
	QCPP_ENTERF(14019, 3);
	// void() ad_dguard_atkB2 =[ $w_attack3,  ad_dguard_atkB3 ] {ad_ai_charge(7);};
	QCPP_STATE(147.0f, G->ad_dguard_atkB3);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(556944, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:284
void ad_dguard_atkB3 ()
{
	QCPP_ENTERF(14020, 3);
	// void() ad_dguard_atkB3 =[ $w_attack4,  ad_dguard_atkB4 ] {ad_ai_charge(4);};
	QCPP_STATE(148.0f, G->ad_dguard_atkB4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(556948, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:285
void ad_dguard_atkB4 ()
{
	QCPP_ENTERF(14021, 3);
	// void() ad_dguard_atkB4 =[ $w_attack5,  ad_dguard_atkB5 ] {ad_ai_charge(0);};
	QCPP_STATE(149.0f, G->ad_dguard_atkB5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(556952, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:286
void ad_dguard_atkB5 ()
{
	QCPP_ENTERF(14022, 3);
	// void() ad_dguard_atkB5 =[ $w_attack6,  ad_dguard_atkB6 ] {ad_ai_charge(3); ad_dguard_sword_sound();};
	QCPP_STATE(150.0f, G->ad_dguard_atkB6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(556956, 1, qct::ad_ai_charge);
	QCPP_CALL(556957, 0, qct::ad_dguard_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:287
void ad_dguard_atkB6 ()
{
	QCPP_ENTERF(14023, 3);
	// void() ad_dguard_atkB6 =[ $w_attack7,  ad_dguard_atkB7 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4); ad_ai_melee();};
	QCPP_STATE(151.0f, G->ad_dguard_atkB7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(556961, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(556963, 1, qct::ad_ai_charge);
	QCPP_CALL(556964, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:288
void ad_dguard_atkB7 ()
{
	QCPP_ENTERF(14024, 3);
	// void() ad_dguard_atkB7 =[ $w_attack8,  ad_dguard_atkB8 ] {ad_ai_charge(1); ad_ai_melee();};
	QCPP_STATE(152.0f, G->ad_dguard_atkB8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(556968, 1, qct::ad_ai_charge);
	QCPP_CALL(556969, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:289
void ad_dguard_atkB8 ()
{
	QCPP_ENTERF(14025, 3);
	// void() ad_dguard_atkB8 =[ $w_attack9,  ad_dguard_atkB9 ] {ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(153.0f, G->ad_dguard_atkB9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(556973, 1, qct::ad_ai_charge);
	QCPP_CALL(556974, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:290
void ad_dguard_atkB9 ()
{
	QCPP_ENTERF(14026, 3);
	// void() ad_dguard_atkB9 =[ $w_attack10, ad_dguard_atkB10] {ad_ai_charge(1);};
	QCPP_STATE(154.0f, G->ad_dguard_atkB10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(556978, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:291
void ad_dguard_atkB10 ()
{
	QCPP_ENTERF(14027, 3);
	// void() ad_dguard_atkB10= [ $w_attack11, ad_dguard_atkB11] {ad_ai_charge(1);};
	QCPP_STATE(155.0f, G->ad_dguard_atkB11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(556982, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:292
void ad_dguard_atkB11 ()
{
	QCPP_ENTERF(14028, 3);
	// void() ad_dguard_atkB11 =[ $w_attack12, ad_dguard_atkB12 ] {ad_ai_charge(0);};
	QCPP_STATE(156.0f, G->ad_dguard_atkB12);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(556986, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:293
void ad_dguard_atkB12 ()
{
	QCPP_ENTERF(14029, 3);
	// void() ad_dguard_atkB12 =[ $w_attack13, ad_dguard_atkB13 ] {ad_ai_charge(7);};
	QCPP_STATE(157.0f, G->ad_dguard_atkB13);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(556990, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:294
void ad_dguard_atkB13 ()
{
	QCPP_ENTERF(14030, 3);
	// void() ad_dguard_atkB13 =[ $w_attack14, ad_dguard_atkB14 ] {ad_ai_charge(4);};
	QCPP_STATE(158.0f, G->ad_dguard_atkB14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(556994, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:295
void ad_dguard_atkB14 ()
{
	QCPP_ENTERF(14031, 3);
	// void() ad_dguard_atkB14 =[ $w_attack15, ad_dguard_atkB15 ] {ad_ai_charge(0); ad_dguard_sword_sound();};
	QCPP_STATE(159.0f, G->ad_dguard_atkB15);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(556998, 1, qct::ad_ai_charge);
	QCPP_CALL(556999, 0, qct::ad_dguard_sword_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:296
void ad_dguard_atkB15 ()
{
	QCPP_ENTERF(14032, 3);
	// void() ad_dguard_atkB15 =[ $w_attack16, ad_dguard_atkB16 ] {ad_ai_charge(3);};
	QCPP_STATE(160.0f, G->ad_dguard_atkB16);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(557003, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:297
void ad_dguard_atkB16 ()
{
	QCPP_ENTERF(14033, 3);
	// void() ad_dguard_atkB16 =[ $w_attack17, ad_dguard_atkB17 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4); ad_ai_melee();};
	QCPP_STATE(161.0f, G->ad_dguard_atkB17);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(557007, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(557009, 1, qct::ad_ai_charge);
	QCPP_CALL(557010, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:298
void ad_dguard_atkB17 ()
{
	QCPP_ENTERF(14034, 3);
	// void() ad_dguard_atkB17 =[ $w_attack18, ad_dguard_atkB18 ] {ad_ai_charge(1); ad_ai_melee();};
	QCPP_STATE(162.0f, G->ad_dguard_atkB18);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(557014, 1, qct::ad_ai_charge);
	QCPP_CALL(557015, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:299
void ad_dguard_atkB18 ()
{
	QCPP_ENTERF(14035, 3);
	// void() ad_dguard_atkB18 =[ $w_attack19, ad_dguard_atkB19 ] {ad_ai_charge(3); ad_ai_melee();};
	QCPP_STATE(163.0f, G->ad_dguard_atkB19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(557019, 1, qct::ad_ai_charge);
	QCPP_CALL(557020, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:300
void ad_dguard_atkB19 ()
{
	QCPP_ENTERF(14036, 3);
	// void() ad_dguard_atkB19 =[ $w_attack20, ad_dguard_atkB20] {ad_ai_charge(1);};
	QCPP_STATE(164.0f, G->ad_dguard_atkB20);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(557024, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:301
void ad_dguard_atkB20 ()
{
	QCPP_ENTERF(14037, 3);
	// void() ad_dguard_atkB20=[ $w_attack21,  ad_dguard_atkB21] {ad_ai_charge(1);};
	QCPP_STATE(165.0f, G->ad_dguard_atkB21);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(557028, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:302
void ad_dguard_atkB21 ()
{
	QCPP_ENTERF(14038, 3);
	// void() ad_dguard_atkB21=[ $w_attack22,  ad_dguard_run1 ] {ad_ai_charge(5);};
	QCPP_STATE(166.0f, G->ad_dguard_run1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(557032, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:312
void ad_dguard_melee ()
{
	QCPP_ENTERF(14039, 10);
	float ad_len;
	int t0;
	glm::vec3 v0;
	// ad_len = vlen(self.enemy.origin + self.enemy.view_ofs - (self.origin + self.view_ofs));
	v0 = E(E(G->self)->enemy)->origin;
	v0 = v0 + E(E(G->self)->enemy)->view_ofs;
	ad_len = qbi::vlen(v0 - (E(G->self)->origin + E(G->self)->view_ofs));
	// if ( ad_len < ad_MONAI_MELEEKNIGHT ) {
	if (ad_len < G->VR_TD_FROM_)
	{
		// if (random() > 0.5) ad_dguard_atk1();
		t0 = QI(qbi::random() > 0.5f);
		if (t0)
		{
			qc::ad_dguard_atk1();
			// else ad_dguard_atkB1();
			goto s557060;
		}
		qc::ad_dguard_atkB1();
		// };
		QCPP_LEAVE(); return;
	}
	// if (random() > 0.5) ad_dguard_runatk1();
	t0 = QI(qbi::random() > 0.5f);
	if (t0)
	{
		qc::ad_dguard_runatk1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_dguard_runatkB1();
	qc::ad_dguard_runatkB1();
	// };
s557060:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:332
void ad_dguard_painA1 ()
{
	QCPP_ENTERF(14040, 2);
	// void() ad_dguard_painA1 =[ $painA1,  ad_dguard_painA2 ] {};
	QCPP_STATE(167.0f, G->ad_dguard_painA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:333
void ad_dguard_painA2 ()
{
	QCPP_ENTERF(14041, 2);
	// void() ad_dguard_painA2 =[ $painA2,  ad_dguard_painA3 ] {};
	QCPP_STATE(168.0f, G->ad_dguard_painA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:334
void ad_dguard_painA3 ()
{
	QCPP_ENTERF(14042, 2);
	// void() ad_dguard_painA3 =[ $painA3,  ad_dguard_painA4 ] {};
	QCPP_STATE(169.0f, G->ad_dguard_painA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:335
void ad_dguard_painA4 ()
{
	QCPP_ENTERF(14043, 2);
	// void() ad_dguard_painA4 =[ $painA4,  ad_dguard_painA5 ] {};
	QCPP_STATE(170.0f, G->ad_dguard_painA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:336
void ad_dguard_painA5 ()
{
	QCPP_ENTERF(14044, 2);
	// void() ad_dguard_painA5 =[ $painA5,  ad_dguard_run1 ] {};
	QCPP_STATE(171.0f, G->ad_dguard_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:338
void ad_dguard_painD1 ()
{
	QCPP_ENTERF(14045, 2);
	// void() ad_dguard_painD1 =[ $painD1,  ad_dguard_painD2 ] {};
	QCPP_STATE(172.0f, G->ad_dguard_painD2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:339
void ad_dguard_painD2 ()
{
	QCPP_ENTERF(14046, 2);
	// void() ad_dguard_painD2 =[ $painD2,  ad_dguard_painD3 ] {};
	QCPP_STATE(173.0f, G->ad_dguard_painD3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:340
void ad_dguard_painD3 ()
{
	QCPP_ENTERF(14047, 2);
	// void() ad_dguard_painD3 =[ $painD3,  ad_dguard_painD4 ] {};
	QCPP_STATE(174.0f, G->ad_dguard_painD4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:341
void ad_dguard_painD4 ()
{
	QCPP_ENTERF(14048, 3);
	// void() ad_dguard_painD4 =[ $painD4,  ad_dguard_painD5 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(175.0f, G->ad_dguard_painD5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(557079, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:342
void ad_dguard_painD5 ()
{
	QCPP_ENTERF(14049, 2);
	// void() ad_dguard_painD5 =[ $painD5,  ad_dguard_painD6 ] {};
	QCPP_STATE(176.0f, G->ad_dguard_painD6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:343
void ad_dguard_painD6 ()
{
	QCPP_ENTERF(14050, 2);
	// void() ad_dguard_painD6 =[ $painD6,  ad_dguard_painD7 ] {};
	QCPP_STATE(177.0f, G->ad_dguard_painD7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:344
void ad_dguard_painD7 ()
{
	QCPP_ENTERF(14051, 2);
	// void() ad_dguard_painD7 =[ $painD7,  ad_dguard_painD8 ] {};
	QCPP_STATE(178.0f, G->ad_dguard_painD8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:345
void ad_dguard_painD8 ()
{
	QCPP_ENTERF(14052, 3);
	// void() ad_dguard_painD8 =[ $painD8,  ad_dguard_painD9 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(179.0f, G->ad_dguard_painD9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(557089, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:346
void ad_dguard_painD9 ()
{
	QCPP_ENTERF(14053, 2);
	// void() ad_dguard_painD9 =[ $painD9,  ad_dguard_painD10 ] {};
	QCPP_STATE(180.0f, G->ad_dguard_painD10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:347
void ad_dguard_painD10 ()
{
	QCPP_ENTERF(14054, 2);
	// void() ad_dguard_painD10=[ $painD10,  ad_dguard_painD11 ] {};
	QCPP_STATE(181.0f, G->ad_dguard_painD11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:348
void ad_dguard_painD11 ()
{
	QCPP_ENTERF(14055, 2);
	// void() ad_dguard_painD11=[ $painD11,  ad_dguard_run1 ] {};
	QCPP_STATE(182.0f, G->ad_dguard_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:351
void ad_dguard_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(14056, 3);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = E(G->self)->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = E(G->self)->ad_pain_check == 2.0f;
		}
		if (t0 || t1)
		{
			// if (random() < 0.85) ad_dguard_painA1 ();  // classic, body recoil
			t0 = qbi::random() < 0.850000024f;
			if (QI(t0))
			{
				qc::ad_dguard_painA1();
				// };
				QCPP_LEAVE(); return;
			}
			// ad_dguard_painD1 ();           // Cool stumble, hand over mouth
			qc::ad_dguard_painD1();
			// self.ad_pain_finished = time + 2;    // long animation
			QSETF(G->self, fld::ad_pain_finished, 557123, G->time + 2.0f);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:370
void ad_dguard_dieA1 ()
{
	QCPP_ENTERF(14057, 3);
	// void() ad_dguard_dieA1 =[ $deathA1, ad_dguard_dieA2 ] {ad_ai_forward(5);};
	QCPP_STATE(195.0f, G->ad_dguard_dieA2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(557128, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:371
void ad_dguard_dieA2 ()
{
	QCPP_ENTERF(14058, 2);
	// void() ad_dguard_dieA2 =[ $deathA2, ad_dguard_dieA3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	QCPP_STATE(196.0f, G->ad_dguard_dieA3);
	QCPP_CALL(557131, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(557133, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:372
void ad_dguard_dieA3 ()
{
	QCPP_ENTERF(14059, 2);
	// void() ad_dguard_dieA3 =[ $deathA3, ad_dguard_dieA4 ] {ad_monster_check_gib();
	QCPP_STATE(197.0f, G->ad_dguard_dieA4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	QSETF(G->self, fld::solid, 557137, 0.0f);
	qc::ad_ai_forward(7.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:374
void ad_dguard_dieA4 ()
{
	QCPP_ENTERF(14060, 2);
	// void() ad_dguard_dieA4 =[ $deathA4, ad_dguard_dieA5 ] {};
	QCPP_STATE(198.0f, G->ad_dguard_dieA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:375
void ad_dguard_dieA5 ()
{
	QCPP_ENTERF(14061, 2);
	// void() ad_dguard_dieA5 =[ $deathA5, ad_dguard_dieA6 ] {};
	QCPP_STATE(199.0f, G->ad_dguard_dieA6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:376
void ad_dguard_dieA6 ()
{
	QCPP_ENTERF(14062, 7);
	// void() ad_dguard_dieA6 =[ $deathA6, ad_dguard_dieA7 ] {
	QCPP_STATE(200.0f, G->ad_dguard_dieA7);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALA;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(557152, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:378
void ad_dguard_dieA7 ()
{
	QCPP_ENTERF(14063, 2);
	// void() ad_dguard_dieA7 =[ $deathA7, ad_dguard_dieA8 ] {};
	QCPP_STATE(201.0f, G->ad_dguard_dieA8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:379
void ad_dguard_dieA8 ()
{
	QCPP_ENTERF(14064, 3);
	// void() ad_dguard_dieA8 =[ $deathA8, ad_dguard_dieA9 ] {ad_ai_forward(10);};
	QCPP_STATE(202.0f, G->ad_dguard_dieA9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(557158, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:380
void ad_dguard_dieA9 ()
{
	QCPP_ENTERF(14065, 3);
	// void() ad_dguard_dieA9 =[ $deathA9, ad_dguard_dieA10 ] {ad_ai_forward(11);};
	QCPP_STATE(203.0f, G->ad_dguard_dieA10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(557162, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:381
void ad_dguard_dieA10 ()
{
	QCPP_ENTERF(14066, 2);
	// void() ad_dguard_dieA10 =[ $deathA10, ad_dguard_dieA11 ] {};
	QCPP_STATE(204.0f, G->ad_dguard_dieA11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:382
void ad_dguard_dieA11 ()
{
	QCPP_ENTERF(14067, 2);
	// void() ad_dguard_dieA11 =[ $deathA11, ad_dguard_dieA12 ] {ad_monster_death_postcheck();};
	QCPP_STATE(205.0f, G->ad_dguard_dieA12);
	QCPP_CALL(557167, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:383
void ad_dguard_dieA12 ()
{
	QCPP_ENTERF(14068, 2);
	// void() ad_dguard_dieA12 =[ $deathA12, ad_dguard_dieA12 ] {ad_monster_deadbody_check();};
	QCPP_STATE(206.0f, G->ad_dguard_dieA12);
	QCPP_CALL(557170, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:385
void ad_dguard_dieB1 ()
{
	QCPP_ENTERF(14069, 2);
	// void() ad_dguard_dieB1 =[ $deathB1, ad_dguard_dieB2 ] {};
	QCPP_STATE(207.0f, G->ad_dguard_dieB2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:386
void ad_dguard_dieB2 ()
{
	QCPP_ENTERF(14070, 2);
	// void() ad_dguard_dieB2 =[ $deathB2, ad_dguard_dieB3 ] {ad_monster_check_gib();};
	QCPP_STATE(208.0f, G->ad_dguard_dieB3);
	QCPP_CALL(557175, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:387
void ad_dguard_dieB3 ()
{
	QCPP_ENTERF(14071, 2);
	// void() ad_dguard_dieB3 =[ $deathB3, ad_dguard_dieB4 ] {ad_monster_check_gib();
	QCPP_STATE(209.0f, G->ad_dguard_dieB4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 557179, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:389
void ad_dguard_dieB4 ()
{
	QCPP_ENTERF(14072, 2);
	// void() ad_dguard_dieB4 =[ $deathB4, ad_dguard_dieB5 ] {};
	QCPP_STATE(210.0f, G->ad_dguard_dieB5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:390
void ad_dguard_dieB5 ()
{
	QCPP_ENTERF(14073, 2);
	// void() ad_dguard_dieB5 =[ $deathB5, ad_dguard_dieB6 ] {};
	QCPP_STATE(211.0f, G->ad_dguard_dieB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:391
void ad_dguard_dieB6 ()
{
	QCPP_ENTERF(14074, 2);
	// void() ad_dguard_dieB6 =[ $deathB6, ad_dguard_dieB7 ] {};
	QCPP_STATE(212.0f, G->ad_dguard_dieB7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:392
void ad_dguard_dieB7 ()
{
	QCPP_ENTERF(14075, 2);
	// void() ad_dguard_dieB7 =[ $deathB7, ad_dguard_dieB8 ] {};
	QCPP_STATE(213.0f, G->ad_dguard_dieB8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:393
void ad_dguard_dieB8 ()
{
	QCPP_ENTERF(14076, 2);
	// void() ad_dguard_dieB8 =[ $deathB8, ad_dguard_dieB9 ] {};
	QCPP_STATE(214.0f, G->ad_dguard_dieB9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:394
void ad_dguard_dieB9 ()
{
	QCPP_ENTERF(14077, 7);
	// void() ad_dguard_dieB9 =[ $deathB9, ad_dguard_dieB10 ] {
	QCPP_STATE(215.0f, G->ad_dguard_dieB10);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALB;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(557198, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:396
void ad_dguard_dieB10 ()
{
	QCPP_ENTERF(14078, 2);
	// void() ad_dguard_dieB10 =[ $deathB10, ad_dguard_dieB11 ] {};
	QCPP_STATE(216.0f, G->ad_dguard_dieB11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:397
void ad_dguard_dieB11 ()
{
	QCPP_ENTERF(14079, 2);
	// void() ad_dguard_dieB11 =[ $deathB11, ad_dguard_dieB12 ] {};
	QCPP_STATE(217.0f, G->ad_dguard_dieB12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:398
void ad_dguard_dieB12 ()
{
	QCPP_ENTERF(14080, 2);
	// void() ad_dguard_dieB12 =[ $deathB12, ad_dguard_dieB13 ] {};
	QCPP_STATE(218.0f, G->ad_dguard_dieB13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:399
void ad_dguard_dieB13 ()
{
	QCPP_ENTERF(14081, 2);
	// void() ad_dguard_dieB13 =[ $deathB13, ad_dguard_dieB14 ] {};
	QCPP_STATE(219.0f, G->ad_dguard_dieB14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:400
void ad_dguard_dieB14 ()
{
	QCPP_ENTERF(14082, 2);
	// void() ad_dguard_dieB14 =[ $deathB14, ad_dguard_dieB15 ] {};
	QCPP_STATE(220.0f, G->ad_dguard_dieB15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:401
void ad_dguard_dieB15 ()
{
	QCPP_ENTERF(14083, 2);
	// void() ad_dguard_dieB15 =[ $deathB15, ad_dguard_dieB16 ] {};
	QCPP_STATE(221.0f, G->ad_dguard_dieB16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:402
void ad_dguard_dieB16 ()
{
	QCPP_ENTERF(14084, 2);
	// void() ad_dguard_dieB16 =[ $deathB16, ad_dguard_dieB17 ] {};
	QCPP_STATE(222.0f, G->ad_dguard_dieB17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:403
void ad_dguard_dieB17 ()
{
	QCPP_ENTERF(14085, 2);
	// void() ad_dguard_dieB17 =[ $deathB17, ad_dguard_dieB18 ] {};
	QCPP_STATE(223.0f, G->ad_dguard_dieB18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:404
void ad_dguard_dieB18 ()
{
	QCPP_ENTERF(14086, 2);
	// void() ad_dguard_dieB18 =[ $deathB18, ad_dguard_dieB19 ] {};
	QCPP_STATE(224.0f, G->ad_dguard_dieB19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:405
void ad_dguard_dieB19 ()
{
	QCPP_ENTERF(14087, 2);
	// void() ad_dguard_dieB19 =[ $deathB19, ad_dguard_dieB20 ] {ad_monster_death_postcheck();};
	QCPP_STATE(225.0f, G->ad_dguard_dieB20);
	QCPP_CALL(557219, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:406
void ad_dguard_dieB20 ()
{
	QCPP_ENTERF(14088, 2);
	// void() ad_dguard_dieB20 =[ $deathB20, ad_dguard_dieB20 ] {ad_monster_deadbody_check();};
	QCPP_STATE(226.0f, G->ad_dguard_dieB20);
	QCPP_CALL(557222, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:408
void ad_dguard_dieC1 ()
{
	QCPP_ENTERF(14089, 3);
	// void() ad_dguard_dieC1 =[ $deathC1, ad_dguard_dieC2 ] {ad_ai_forward(5);};
	QCPP_STATE(227.0f, G->ad_dguard_dieC2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(557226, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:409
void ad_dguard_dieC2 ()
{
	QCPP_ENTERF(14090, 2);
	// void() ad_dguard_dieC2 =[ $deathC2, ad_dguard_dieC3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	QCPP_STATE(228.0f, G->ad_dguard_dieC3);
	QCPP_CALL(557229, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(557231, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:410
void ad_dguard_dieC3 ()
{
	QCPP_ENTERF(14091, 2);
	// void() ad_dguard_dieC3 =[ $deathC3, ad_dguard_dieC4 ] {ad_monster_check_gib();
	QCPP_STATE(229.0f, G->ad_dguard_dieC4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	QSETF(G->self, fld::solid, 557235, 0.0f);
	qc::ad_ai_forward(7.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:412
void ad_dguard_dieC4 ()
{
	QCPP_ENTERF(14092, 2);
	// void() ad_dguard_dieC4 =[ $deathC4, ad_dguard_dieC5 ] {};
	QCPP_STATE(230.0f, G->ad_dguard_dieC5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:413
void ad_dguard_dieC5 ()
{
	QCPP_ENTERF(14093, 7);
	// void() ad_dguard_dieC5 =[ $deathC5, ad_dguard_dieC6 ] {
	QCPP_STATE(231.0f, G->ad_dguard_dieC6);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALA, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALA;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(557248, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:415
void ad_dguard_dieC6 ()
{
	QCPP_ENTERF(14094, 2);
	// void() ad_dguard_dieC6 =[ $deathC6, ad_dguard_dieC7 ] {};
	QCPP_STATE(232.0f, G->ad_dguard_dieC7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:416
void ad_dguard_dieC7 ()
{
	QCPP_ENTERF(14095, 2);
	// void() ad_dguard_dieC7 =[ $deathC7, ad_dguard_dieC8 ] {};
	QCPP_STATE(233.0f, G->ad_dguard_dieC8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:417
void ad_dguard_dieC8 ()
{
	QCPP_ENTERF(14096, 3);
	// void() ad_dguard_dieC8 =[ $deathC8, ad_dguard_dieC9 ] {ad_ai_forward(10);};
	QCPP_STATE(234.0f, G->ad_dguard_dieC9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(557256, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:418
void ad_dguard_dieC9 ()
{
	QCPP_ENTERF(14097, 3);
	// void() ad_dguard_dieC9 =[ $deathC9, ad_dguard_dieC10 ] {ad_ai_forward(11);};
	QCPP_STATE(235.0f, G->ad_dguard_dieC10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(557260, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:419
void ad_dguard_dieC10 ()
{
	QCPP_ENTERF(14098, 2);
	// void() ad_dguard_dieC10 =[ $deathC10, ad_dguard_dieC11 ] {};
	QCPP_STATE(236.0f, G->ad_dguard_dieC11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:420
void ad_dguard_dieC11 ()
{
	QCPP_ENTERF(14099, 2);
	// void() ad_dguard_dieC11 =[ $deathC11, ad_dguard_dieC12 ] {};
	QCPP_STATE(237.0f, G->ad_dguard_dieC12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:421
void ad_dguard_dieC12 ()
{
	QCPP_ENTERF(14100, 2);
	// void() ad_dguard_dieC12 =[ $deathC12, ad_dguard_dieC13 ] {};
	QCPP_STATE(238.0f, G->ad_dguard_dieC13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:422
void ad_dguard_dieC13 ()
{
	QCPP_ENTERF(14101, 2);
	// void() ad_dguard_dieC13 =[ $deathC13, ad_dguard_dieC14 ] {ad_monster_death_postcheck();};
	QCPP_STATE(239.0f, G->ad_dguard_dieC14);
	QCPP_CALL(557269, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:423
void ad_dguard_dieC14 ()
{
	QCPP_ENTERF(14102, 2);
	// void() ad_dguard_dieC14 =[ $deathC14, ad_dguard_dieC14 ] {ad_monster_deadbody_check();};
	QCPP_STATE(240.0f, G->ad_dguard_dieC14);
	QCPP_CALL(557272, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:427
void ad_dguard_dieD1 ()
{
	QCPP_ENTERF(14103, 2);
	// void() ad_dguard_dieD1 =[ $deathD1, ad_dguard_dieD2 ] {};
	QCPP_STATE(241.0f, G->ad_dguard_dieD2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:428
void ad_dguard_dieD2 ()
{
	QCPP_ENTERF(14104, 2);
	// void() ad_dguard_dieD2 =[ $deathD2, ad_dguard_dieD3 ] {ad_monster_check_gib();};
	QCPP_STATE(242.0f, G->ad_dguard_dieD3);
	QCPP_CALL(557277, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:429
void ad_dguard_dieD3 ()
{
	QCPP_ENTERF(14105, 2);
	// void() ad_dguard_dieD3 =[ $deathD3, ad_dguard_dieD4 ] {ad_monster_check_gib();
	QCPP_STATE(243.0f, G->ad_dguard_dieD4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 557281, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:431
void ad_dguard_dieD4 ()
{
	QCPP_ENTERF(14106, 2);
	// void() ad_dguard_dieD4 =[ $deathD4, ad_dguard_dieD5 ] {};
	QCPP_STATE(244.0f, G->ad_dguard_dieD5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:432
void ad_dguard_dieD5 ()
{
	QCPP_ENTERF(14107, 2);
	// void() ad_dguard_dieD5 =[ $deathD5, ad_dguard_dieD6 ] {};
	QCPP_STATE(245.0f, G->ad_dguard_dieD6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:433
void ad_dguard_dieD6 ()
{
	QCPP_ENTERF(14108, 2);
	// void() ad_dguard_dieD6 =[ $deathD6, ad_dguard_dieD7 ] {};
	QCPP_STATE(246.0f, G->ad_dguard_dieD7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:434
void ad_dguard_dieD7 ()
{
	QCPP_ENTERF(14109, 2);
	// void() ad_dguard_dieD7 =[ $deathD7, ad_dguard_dieD8 ] {};
	QCPP_STATE(247.0f, G->ad_dguard_dieD8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:435
void ad_dguard_dieD8 ()
{
	QCPP_ENTERF(14110, 7);
	// void() ad_dguard_dieD8 =[ $deathD8, ad_dguard_dieD9 ] {
	QCPP_STATE(248.0f, G->ad_dguard_dieD9);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_METALB, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_METALB;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(557298, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:437
void ad_dguard_dieD9 ()
{
	QCPP_ENTERF(14111, 2);
	// void() ad_dguard_dieD9 =[ $deathD9, ad_dguard_dieD10 ] {};
	QCPP_STATE(249.0f, G->ad_dguard_dieD10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:438
void ad_dguard_dieD10 ()
{
	QCPP_ENTERF(14112, 2);
	// void() ad_dguard_dieD10 =[ $deathD10, ad_dguard_dieD11 ] {};
	QCPP_STATE(250.0f, G->ad_dguard_dieD11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:439
void ad_dguard_dieD11 ()
{
	QCPP_ENTERF(14113, 2);
	// void() ad_dguard_dieD11 =[ $deathD11, ad_dguard_dieD12 ] {};
	QCPP_STATE(251.0f, G->ad_dguard_dieD12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:440
void ad_dguard_dieD12 ()
{
	QCPP_ENTERF(14114, 2);
	// void() ad_dguard_dieD12 =[ $deathD12, ad_dguard_dieD13 ] {};
	QCPP_STATE(252.0f, G->ad_dguard_dieD13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:441
void ad_dguard_dieD13 ()
{
	QCPP_ENTERF(14115, 2);
	// void() ad_dguard_dieD13 =[ $deathD13, ad_dguard_dieD14 ] {};
	QCPP_STATE(253.0f, G->ad_dguard_dieD14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:442
void ad_dguard_dieD14 ()
{
	QCPP_ENTERF(14116, 2);
	// void() ad_dguard_dieD14 =[ $deathD14, ad_dguard_dieD15 ] {ad_monster_death_postcheck();};
	QCPP_STATE(254.0f, G->ad_dguard_dieD15);
	QCPP_CALL(557311, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:443
void ad_dguard_dieD15 ()
{
	QCPP_ENTERF(14117, 2);
	// void() ad_dguard_dieD15 =[ $deathD15, ad_dguard_dieD15 ] {ad_monster_deadbody_check();};
	QCPP_STATE(255.0f, G->ad_dguard_dieD15);
	QCPP_CALL(557314, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:446
void ad_dguard_die ()
{
	QCPP_ENTERF(14118, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "knight/kdeath.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55557, "knight/kdeath.wav"), 1.0f, G->TRUE_);
		// if (random() > 0.75) ad_dguard_dieC1 ();    // Forward - platoon like
		t0 = qbi::random() > 0.75f;
		if (QI(t0))
		{
			qc::ad_dguard_dieC1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (random() > 0.5) ad_dguard_dieA1 ();  // Forward - standard
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_dguard_dieA1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_dguard_dieB1 ();            // Backward - standard
		qc::ad_dguard_dieB1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:461
void ad_dguard_sword_sound ()
{
	QCPP_ENTERF(14119, 1);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 557338, F(OFS_RETURN));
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
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguard.qc:473
void ad_monster_dguard ()
{
	QCPP_ENTERF(14120, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_DGUARD)) return; // AD support: an armed death guard with its sword (vr_humrepl.qc; vr_agrunt_repl_dguard)
	t0 = qc::VR_HUM_Replace(G->QVR_HS_RIGHT_UPPER_HOLSTER_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_dguard.mdl";
	QSETI(G->self, fld::mdl, 557386, QSTR(68951, "progs/mon_dguard.mdl"));
	// self.ad_headmdl = "progs/h_dguard.mdl";    // Large head
	QSETI(G->self, fld::ad_headmdl, 557388, QSTR(68952, "progs/h_dguard.mdl"));
	// self.ad_gib1mdl = "progs/w_dguardsword.mdl";  // Unique sword
	QSETI(G->self, fld::ad_gib1mdl, 557390, QSTR(68953, "progs/w_dguardsword.mdl"));
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl";  // left foot
	QSETI(G->self, fld::ad_gib2mdl, 557392, QSTR(68455, "progs/gib_knfoot_l.mdl"));
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	QSETI(G->self, fld::ad_gib3mdl, 557394, QSTR(68456, "progs/gib_knfoot_r.mdl"));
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
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	QSETF(G->self, fld::ad_gib1sound, 557406, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = "";
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib2mdl, 557411, QSTR(53425, ""));
	}
	// if (random() < 0.5) self.ad_gib3mdl = "";
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib3mdl, 557416, QSTR(53425, ""));
	}
	// self.ad_idle_sound = "knight/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 557418, QSTR(55559, "knight/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound ("knight/kdeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55557, "knight/kdeath.wav"));
	// self.ad_pain_sound = "knight/khurt.wav";
	QSETI(G->self, fld::ad_pain_sound, 557424, QSTR(55558, "knight/khurt.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// self.ad_sight_sound = "knight/ksight.wav";
	QSETI(G->self, fld::ad_sight_sound, 557436, QSTR(53629, "knight/ksight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 557444, G->MOVETYPE_BOUNCE_);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 557446, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 557448, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 557453, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 30;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 557458, 30.0f);
	}
	// self.ad_gibhealth = -35;
	QSETF(G->self, fld::ad_gibhealth, 557460, -35.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 557462, 0.0f);
	// self.ad_pain_flinch = 20;
	QSETF(G->self, fld::ad_pain_flinch, 557464, 20.0f);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	QSETF(G->self, fld::ad_steptype, 557466, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_deathstring = " was chopped up by a Death Guard\n";
	QSETI(G->self, fld::ad_deathstring, 557468, QSTR(68954, " was chopped up by a Death Guard\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 557470, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 557472, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 557474, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 557476, 0.0f);
	// self.ad_th_stand = ad_dguard_stand1;
	QSETI(G->self, fld::ad_th_stand, 557478, G->ad_dguard_stand1);
	// self.ad_th_walk = ad_dguard_walk1;
	QSETI(G->self, fld::ad_th_walk, 557480, G->ad_dguard_walk1);
	// self.ad_th_run = ad_dguard_run1;
	QSETI(G->self, fld::ad_th_run, 557482, G->ad_dguard_run1);
	// self.ad_th_melee = ad_dguard_melee;
	QSETI(G->self, fld::ad_th_melee, 557484, G->ad_dguard_melee);
	// self.ad_th_pain = ad_dguard_pain;
	QSETI(G->self, fld::ad_th_pain, 557486, G->ad_dguard_pain);
	// self.ad_th_die = ad_dguard_die;
	QSETI(G->self, fld::ad_th_die, 557488, G->ad_dguard_die);
	// self.ad_classtype = ad_CT_MONDGUARD;
	QSETF(G->self, fld::ad_classtype, 557490, G->VR_LEAN_RANGE_);
	// self.ad_classgroup = ad_CG_KNIGHT;
	QSETF(G->self, fld::ad_classgroup, 557492, G->ad_CG_KNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 557494, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dguard_standA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA1 ();
	QCPP_DONEG();
}
void ad_dguard_standA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA2 ();
	QCPP_DONEG();
}
void ad_dguard_standA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA3 ();
	QCPP_DONEG();
}
void ad_dguard_standA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA4 ();
	QCPP_DONEG();
}
void ad_dguard_standA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA5 ();
	QCPP_DONEG();
}
void ad_dguard_standA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA6 ();
	QCPP_DONEG();
}
void ad_dguard_standA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA7 ();
	QCPP_DONEG();
}
void ad_dguard_standA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA8 ();
	QCPP_DONEG();
}
void ad_dguard_standA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA9 ();
	QCPP_DONEG();
}
void ad_dguard_standA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA10 ();
	QCPP_DONEG();
}
void ad_dguard_standA11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA11 ();
	QCPP_DONEG();
}
void ad_dguard_standA12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standA12 ();
	QCPP_DONEG();
}
void ad_dguard_standB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB1 ();
	QCPP_DONEG();
}
void ad_dguard_standB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB2 ();
	QCPP_DONEG();
}
void ad_dguard_standB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB3 ();
	QCPP_DONEG();
}
void ad_dguard_standB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB4 ();
	QCPP_DONEG();
}
void ad_dguard_standB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB5 ();
	QCPP_DONEG();
}
void ad_dguard_standB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB6 ();
	QCPP_DONEG();
}
void ad_dguard_standB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB7 ();
	QCPP_DONEG();
}
void ad_dguard_standB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB8 ();
	QCPP_DONEG();
}
void ad_dguard_standB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB9 ();
	QCPP_DONEG();
}
void ad_dguard_standB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB10 ();
	QCPP_DONEG();
}
void ad_dguard_standB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB11 ();
	QCPP_DONEG();
}
void ad_dguard_standB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB12 ();
	QCPP_DONEG();
}
void ad_dguard_standB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB13 ();
	QCPP_DONEG();
}
void ad_dguard_standB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB14 ();
	QCPP_DONEG();
}
void ad_dguard_standB15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB15 ();
	QCPP_DONEG();
}
void ad_dguard_standB16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB16 ();
	QCPP_DONEG();
}
void ad_dguard_standB17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB17 ();
	QCPP_DONEG();
}
void ad_dguard_standB18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB18 ();
	QCPP_DONEG();
}
void ad_dguard_standB19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB19 ();
	QCPP_DONEG();
}
void ad_dguard_standB20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB20 ();
	QCPP_DONEG();
}
void ad_dguard_standB21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB21 ();
	QCPP_DONEG();
}
void ad_dguard_standB22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB22 ();
	QCPP_DONEG();
}
void ad_dguard_standB23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB23 ();
	QCPP_DONEG();
}
void ad_dguard_standB24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standB24 ();
	QCPP_DONEG();
}
void ad_dguard_standC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC1 ();
	QCPP_DONEG();
}
void ad_dguard_standC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC2 ();
	QCPP_DONEG();
}
void ad_dguard_standC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC3 ();
	QCPP_DONEG();
}
void ad_dguard_standC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC4 ();
	QCPP_DONEG();
}
void ad_dguard_standC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC5 ();
	QCPP_DONEG();
}
void ad_dguard_standC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC6 ();
	QCPP_DONEG();
}
void ad_dguard_standC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC7 ();
	QCPP_DONEG();
}
void ad_dguard_standC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC8 ();
	QCPP_DONEG();
}
void ad_dguard_standC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC9 ();
	QCPP_DONEG();
}
void ad_dguard_standC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC10 ();
	QCPP_DONEG();
}
void ad_dguard_standC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC11 ();
	QCPP_DONEG();
}
void ad_dguard_standC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC12 ();
	QCPP_DONEG();
}
void ad_dguard_standC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC13 ();
	QCPP_DONEG();
}
void ad_dguard_standC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC14 ();
	QCPP_DONEG();
}
void ad_dguard_standC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC15 ();
	QCPP_DONEG();
}
void ad_dguard_standC16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC16 ();
	QCPP_DONEG();
}
void ad_dguard_standC17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC17 ();
	QCPP_DONEG();
}
void ad_dguard_standC18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC18 ();
	QCPP_DONEG();
}
void ad_dguard_standC19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC19 ();
	QCPP_DONEG();
}
void ad_dguard_standC20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC20 ();
	QCPP_DONEG();
}
void ad_dguard_standC21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC21 ();
	QCPP_DONEG();
}
void ad_dguard_standC22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC22 ();
	QCPP_DONEG();
}
void ad_dguard_standC23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC23 ();
	QCPP_DONEG();
}
void ad_dguard_standC24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standC24 ();
	QCPP_DONEG();
}
void ad_dguard_standD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD1 ();
	QCPP_DONEG();
}
void ad_dguard_standD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD2 ();
	QCPP_DONEG();
}
void ad_dguard_standD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD3 ();
	QCPP_DONEG();
}
void ad_dguard_standD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD4 ();
	QCPP_DONEG();
}
void ad_dguard_standD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD5 ();
	QCPP_DONEG();
}
void ad_dguard_standD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD6 ();
	QCPP_DONEG();
}
void ad_dguard_standD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD7 ();
	QCPP_DONEG();
}
void ad_dguard_standD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD8 ();
	QCPP_DONEG();
}
void ad_dguard_standD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD9 ();
	QCPP_DONEG();
}
void ad_dguard_standD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD10 ();
	QCPP_DONEG();
}
void ad_dguard_standD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD11 ();
	QCPP_DONEG();
}
void ad_dguard_standD12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD12 ();
	QCPP_DONEG();
}
void ad_dguard_standD13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD13 ();
	QCPP_DONEG();
}
void ad_dguard_standD14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD14 ();
	QCPP_DONEG();
}
void ad_dguard_standD15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD15 ();
	QCPP_DONEG();
}
void ad_dguard_standD16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD16 ();
	QCPP_DONEG();
}
void ad_dguard_standD17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD17 ();
	QCPP_DONEG();
}
void ad_dguard_standD18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD18 ();
	QCPP_DONEG();
}
void ad_dguard_standD19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD19 ();
	QCPP_DONEG();
}
void ad_dguard_standD20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD20 ();
	QCPP_DONEG();
}
void ad_dguard_standD21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD21 ();
	QCPP_DONEG();
}
void ad_dguard_standD22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD22 ();
	QCPP_DONEG();
}
void ad_dguard_standD23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_standD23 ();
	QCPP_DONEG();
}
void ad_dguard_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand1 ();
	QCPP_DONEG();
}
void ad_dguard_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand2 ();
	QCPP_DONEG();
}
void ad_dguard_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand3 ();
	QCPP_DONEG();
}
void ad_dguard_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand4 ();
	QCPP_DONEG();
}
void ad_dguard_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand5 ();
	QCPP_DONEG();
}
void ad_dguard_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand6 ();
	QCPP_DONEG();
}
void ad_dguard_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand7 ();
	QCPP_DONEG();
}
void ad_dguard_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand8 ();
	QCPP_DONEG();
}
void ad_dguard_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand9 ();
	QCPP_DONEG();
}
void ad_dguard_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand10 ();
	QCPP_DONEG();
}
void ad_dguard_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand11 ();
	QCPP_DONEG();
}
void ad_dguard_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_stand12 ();
	QCPP_DONEG();
}
void ad_dguard_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk1 ();
	QCPP_DONEG();
}
void ad_dguard_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk2 ();
	QCPP_DONEG();
}
void ad_dguard_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk3 ();
	QCPP_DONEG();
}
void ad_dguard_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk4 ();
	QCPP_DONEG();
}
void ad_dguard_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk5 ();
	QCPP_DONEG();
}
void ad_dguard_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk6 ();
	QCPP_DONEG();
}
void ad_dguard_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk7 ();
	QCPP_DONEG();
}
void ad_dguard_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk8 ();
	QCPP_DONEG();
}
void ad_dguard_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk9 ();
	QCPP_DONEG();
}
void ad_dguard_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk10 ();
	QCPP_DONEG();
}
void ad_dguard_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk11 ();
	QCPP_DONEG();
}
void ad_dguard_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk12 ();
	QCPP_DONEG();
}
void ad_dguard_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk13 ();
	QCPP_DONEG();
}
void ad_dguard_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_walk14 ();
	QCPP_DONEG();
}
void ad_dguard_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_run1 ();
	QCPP_DONEG();
}
void ad_dguard_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_run2 ();
	QCPP_DONEG();
}
void ad_dguard_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_run3 ();
	QCPP_DONEG();
}
void ad_dguard_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_run4 ();
	QCPP_DONEG();
}
void ad_dguard_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_run5 ();
	QCPP_DONEG();
}
void ad_dguard_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_run6 ();
	QCPP_DONEG();
}
void ad_dguard_runatk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk1 ();
	QCPP_DONEG();
}
void ad_dguard_runatk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk2 ();
	QCPP_DONEG();
}
void ad_dguard_runatk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk3 ();
	QCPP_DONEG();
}
void ad_dguard_runatk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk4 ();
	QCPP_DONEG();
}
void ad_dguard_runatk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk5 ();
	QCPP_DONEG();
}
void ad_dguard_runatk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk6 ();
	QCPP_DONEG();
}
void ad_dguard_runatk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk7 ();
	QCPP_DONEG();
}
void ad_dguard_runatk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk8 ();
	QCPP_DONEG();
}
void ad_dguard_runatk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk9 ();
	QCPP_DONEG();
}
void ad_dguard_runatk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk10 ();
	QCPP_DONEG();
}
void ad_dguard_runatk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatk11 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB1 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB2 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB3 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB4 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB5 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB6 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB7 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB8 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB9 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB10 ();
	QCPP_DONEG();
}
void ad_dguard_runatkB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_runatkB11 ();
	QCPP_DONEG();
}
void ad_dguard_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk1 ();
	QCPP_DONEG();
}
void ad_dguard_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk2 ();
	QCPP_DONEG();
}
void ad_dguard_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk3 ();
	QCPP_DONEG();
}
void ad_dguard_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk4 ();
	QCPP_DONEG();
}
void ad_dguard_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk5 ();
	QCPP_DONEG();
}
void ad_dguard_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk6 ();
	QCPP_DONEG();
}
void ad_dguard_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk7 ();
	QCPP_DONEG();
}
void ad_dguard_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk8 ();
	QCPP_DONEG();
}
void ad_dguard_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk9 ();
	QCPP_DONEG();
}
void ad_dguard_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk10 ();
	QCPP_DONEG();
}
void ad_dguard_atk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atk11 ();
	QCPP_DONEG();
}
void ad_dguard_atkB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB1 ();
	QCPP_DONEG();
}
void ad_dguard_atkB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB2 ();
	QCPP_DONEG();
}
void ad_dguard_atkB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB3 ();
	QCPP_DONEG();
}
void ad_dguard_atkB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB4 ();
	QCPP_DONEG();
}
void ad_dguard_atkB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB5 ();
	QCPP_DONEG();
}
void ad_dguard_atkB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB6 ();
	QCPP_DONEG();
}
void ad_dguard_atkB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB7 ();
	QCPP_DONEG();
}
void ad_dguard_atkB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB8 ();
	QCPP_DONEG();
}
void ad_dguard_atkB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB9 ();
	QCPP_DONEG();
}
void ad_dguard_atkB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB10 ();
	QCPP_DONEG();
}
void ad_dguard_atkB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB11 ();
	QCPP_DONEG();
}
void ad_dguard_atkB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB12 ();
	QCPP_DONEG();
}
void ad_dguard_atkB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB13 ();
	QCPP_DONEG();
}
void ad_dguard_atkB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB14 ();
	QCPP_DONEG();
}
void ad_dguard_atkB15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB15 ();
	QCPP_DONEG();
}
void ad_dguard_atkB16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB16 ();
	QCPP_DONEG();
}
void ad_dguard_atkB17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB17 ();
	QCPP_DONEG();
}
void ad_dguard_atkB18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB18 ();
	QCPP_DONEG();
}
void ad_dguard_atkB19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB19 ();
	QCPP_DONEG();
}
void ad_dguard_atkB20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB20 ();
	QCPP_DONEG();
}
void ad_dguard_atkB21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_atkB21 ();
	QCPP_DONEG();
}
void ad_dguard_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_melee ();
	QCPP_DONEG();
}
void ad_dguard_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painA1 ();
	QCPP_DONEG();
}
void ad_dguard_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painA2 ();
	QCPP_DONEG();
}
void ad_dguard_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painA3 ();
	QCPP_DONEG();
}
void ad_dguard_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painA4 ();
	QCPP_DONEG();
}
void ad_dguard_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painA5 ();
	QCPP_DONEG();
}
void ad_dguard_painD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD1 ();
	QCPP_DONEG();
}
void ad_dguard_painD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD2 ();
	QCPP_DONEG();
}
void ad_dguard_painD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD3 ();
	QCPP_DONEG();
}
void ad_dguard_painD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD4 ();
	QCPP_DONEG();
}
void ad_dguard_painD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD5 ();
	QCPP_DONEG();
}
void ad_dguard_painD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD6 ();
	QCPP_DONEG();
}
void ad_dguard_painD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD7 ();
	QCPP_DONEG();
}
void ad_dguard_painD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD8 ();
	QCPP_DONEG();
}
void ad_dguard_painD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD9 ();
	QCPP_DONEG();
}
void ad_dguard_painD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD10 ();
	QCPP_DONEG();
}
void ad_dguard_painD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_painD11 ();
	QCPP_DONEG();
}
void ad_dguard_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_dguard_dieA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA1 ();
	QCPP_DONEG();
}
void ad_dguard_dieA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA2 ();
	QCPP_DONEG();
}
void ad_dguard_dieA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA3 ();
	QCPP_DONEG();
}
void ad_dguard_dieA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA4 ();
	QCPP_DONEG();
}
void ad_dguard_dieA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA5 ();
	QCPP_DONEG();
}
void ad_dguard_dieA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA6 ();
	QCPP_DONEG();
}
void ad_dguard_dieA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA7 ();
	QCPP_DONEG();
}
void ad_dguard_dieA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA8 ();
	QCPP_DONEG();
}
void ad_dguard_dieA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA9 ();
	QCPP_DONEG();
}
void ad_dguard_dieA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA10 ();
	QCPP_DONEG();
}
void ad_dguard_dieA11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA11 ();
	QCPP_DONEG();
}
void ad_dguard_dieA12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieA12 ();
	QCPP_DONEG();
}
void ad_dguard_dieB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB1 ();
	QCPP_DONEG();
}
void ad_dguard_dieB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB2 ();
	QCPP_DONEG();
}
void ad_dguard_dieB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB3 ();
	QCPP_DONEG();
}
void ad_dguard_dieB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB4 ();
	QCPP_DONEG();
}
void ad_dguard_dieB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB5 ();
	QCPP_DONEG();
}
void ad_dguard_dieB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB6 ();
	QCPP_DONEG();
}
void ad_dguard_dieB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB7 ();
	QCPP_DONEG();
}
void ad_dguard_dieB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB8 ();
	QCPP_DONEG();
}
void ad_dguard_dieB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB9 ();
	QCPP_DONEG();
}
void ad_dguard_dieB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB10 ();
	QCPP_DONEG();
}
void ad_dguard_dieB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB11 ();
	QCPP_DONEG();
}
void ad_dguard_dieB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB12 ();
	QCPP_DONEG();
}
void ad_dguard_dieB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB13 ();
	QCPP_DONEG();
}
void ad_dguard_dieB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB14 ();
	QCPP_DONEG();
}
void ad_dguard_dieB15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB15 ();
	QCPP_DONEG();
}
void ad_dguard_dieB16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB16 ();
	QCPP_DONEG();
}
void ad_dguard_dieB17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB17 ();
	QCPP_DONEG();
}
void ad_dguard_dieB18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB18 ();
	QCPP_DONEG();
}
void ad_dguard_dieB19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB19 ();
	QCPP_DONEG();
}
void ad_dguard_dieB20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieB20 ();
	QCPP_DONEG();
}
void ad_dguard_dieC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC1 ();
	QCPP_DONEG();
}
void ad_dguard_dieC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC2 ();
	QCPP_DONEG();
}
void ad_dguard_dieC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC3 ();
	QCPP_DONEG();
}
void ad_dguard_dieC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC4 ();
	QCPP_DONEG();
}
void ad_dguard_dieC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC5 ();
	QCPP_DONEG();
}
void ad_dguard_dieC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC6 ();
	QCPP_DONEG();
}
void ad_dguard_dieC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC7 ();
	QCPP_DONEG();
}
void ad_dguard_dieC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC8 ();
	QCPP_DONEG();
}
void ad_dguard_dieC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC9 ();
	QCPP_DONEG();
}
void ad_dguard_dieC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC10 ();
	QCPP_DONEG();
}
void ad_dguard_dieC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC11 ();
	QCPP_DONEG();
}
void ad_dguard_dieC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC12 ();
	QCPP_DONEG();
}
void ad_dguard_dieC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC13 ();
	QCPP_DONEG();
}
void ad_dguard_dieC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieC14 ();
	QCPP_DONEG();
}
void ad_dguard_dieD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD1 ();
	QCPP_DONEG();
}
void ad_dguard_dieD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD2 ();
	QCPP_DONEG();
}
void ad_dguard_dieD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD3 ();
	QCPP_DONEG();
}
void ad_dguard_dieD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD4 ();
	QCPP_DONEG();
}
void ad_dguard_dieD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD5 ();
	QCPP_DONEG();
}
void ad_dguard_dieD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD6 ();
	QCPP_DONEG();
}
void ad_dguard_dieD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD7 ();
	QCPP_DONEG();
}
void ad_dguard_dieD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD8 ();
	QCPP_DONEG();
}
void ad_dguard_dieD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD9 ();
	QCPP_DONEG();
}
void ad_dguard_dieD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD10 ();
	QCPP_DONEG();
}
void ad_dguard_dieD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD11 ();
	QCPP_DONEG();
}
void ad_dguard_dieD12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD12 ();
	QCPP_DONEG();
}
void ad_dguard_dieD13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD13 ();
	QCPP_DONEG();
}
void ad_dguard_dieD14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD14 ();
	QCPP_DONEG();
}
void ad_dguard_dieD15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_dieD15 ();
	QCPP_DONEG();
}
void ad_dguard_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_die ();
	QCPP_DONEG();
}
void ad_dguard_sword_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguard_sword_sound ();
	QCPP_DONEG();
}
void ad_monster_dguard ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_dguard ();
	QCPP_DONEG();
}
} // namespace qct
