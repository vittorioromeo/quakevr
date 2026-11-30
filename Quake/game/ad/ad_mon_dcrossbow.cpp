// ad_mon_dcrossbow.cpp -- the game code of QuakeC's ad/ad_mon_dcrossbow.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dcrossbow.h"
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
constexpr int lefty = 471;
constexpr int lip = 528;
constexpr int think = 44;
constexpr int ad_weaponstate = 3462;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_weaponswitch = 3463;
constexpr int ad_attack_track = 3412;
constexpr int ad_attack_chance = 3421;
constexpr int ad_attack_state = 3032;
constexpr int ad_meleecontact = 3457;
constexpr int ad_meleeattack = 3453;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib1sound = 3794;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_soundcom = 3509;
constexpr int ad_pain_sound = 3495;
constexpr int ad_meleehitsound = 3456;
constexpr int ad_sight_sound = 3512;
constexpr int ad_gibtype = 3819;
constexpr int ad_exactskin = 3383;
constexpr int skin = 31;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int ad_meleerange = 3454;
constexpr int ad_attack_offset = 3428;
constexpr int ad_deathstring = 3500;
constexpr int ad_enemymaxdist = 3519;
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
constexpr int ad_th_slide = 3386;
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

// ad/ad_mon_dcrossbow.qc:96
float VR_ADKnightBoltSpeed ()
{
	QCPP_ENTERF(13204, 4);
	float t0;
	// return (ad_SPEED_DCROSS + (ad_skill*ad_SPEED_BOLTSKILL)) * cvar_hget(cvarh_vr_adknight_bolt_scale);
	t0 = G->VR_SHOVE_FRICTION_ + (G->ad_skill * G->MAX_CHARMER_DISTANCE_);
	t0 = t0 * qbi::cvar_hget(G->cvarh_vr_adknight_bolt_scale);
	return QRET(t0);
}

// ad/ad_mon_dcrossbow.qc:104
void ad_dcrossbow_standA1 ()
{
	QCPP_ENTERF(13205, 2);
	// void() ad_dcrossbow_standA1 =[ $standA1, ad_dcrossbow_standA2 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_dcrossbow_standA2);
	QCPP_CALL(551744, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:105
void ad_dcrossbow_standA2 ()
{
	QCPP_ENTERF(13206, 2);
	// void() ad_dcrossbow_standA2 =[ $standA2, ad_dcrossbow_standA3 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_dcrossbow_standA3);
	QCPP_CALL(551747, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:106
void ad_dcrossbow_standA3 ()
{
	QCPP_ENTERF(13207, 2);
	// void() ad_dcrossbow_standA3 =[ $standA3, ad_dcrossbow_standA4 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_dcrossbow_standA4);
	QCPP_CALL(551750, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:107
void ad_dcrossbow_standA4 ()
{
	QCPP_ENTERF(13208, 2);
	// void() ad_dcrossbow_standA4 =[ $standA4, ad_dcrossbow_standA5 ] {ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_dcrossbow_standA5);
	QCPP_CALL(551753, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:108
void ad_dcrossbow_standA5 ()
{
	QCPP_ENTERF(13209, 2);
	// void() ad_dcrossbow_standA5 =[ $standA5, ad_dcrossbow_standA6 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_dcrossbow_standA6);
	QCPP_CALL(551756, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:109
void ad_dcrossbow_standA6 ()
{
	QCPP_ENTERF(13210, 2);
	// void() ad_dcrossbow_standA6 =[ $standA6, ad_dcrossbow_standA7 ] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_dcrossbow_standA7);
	QCPP_CALL(551759, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:110
void ad_dcrossbow_standA7 ()
{
	QCPP_ENTERF(13211, 2);
	// void() ad_dcrossbow_standA7 =[ $standA7, ad_dcrossbow_standA8 ] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_dcrossbow_standA8);
	QCPP_CALL(551762, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:111
void ad_dcrossbow_standA8 ()
{
	QCPP_ENTERF(13212, 2);
	// void() ad_dcrossbow_standA8 =[ $standA8, ad_dcrossbow_standA9 ] {ad_ai_stand();};
	QCPP_STATE(17.0f, G->ad_dcrossbow_standA9);
	QCPP_CALL(551765, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:112
void ad_dcrossbow_standA9 ()
{
	QCPP_ENTERF(13213, 2);
	// void() ad_dcrossbow_standA9 =[ $standA9, ad_dcrossbow_standA10 ] {ad_ai_stand();};
	QCPP_STATE(18.0f, G->ad_dcrossbow_standA10);
	QCPP_CALL(551768, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:113
void ad_dcrossbow_standA10 ()
{
	QCPP_ENTERF(13214, 2);
	// void() ad_dcrossbow_standA10 =[ $standA10, ad_dcrossbow_standA11 ] {ad_ai_stand();};
	QCPP_STATE(19.0f, G->ad_dcrossbow_standA11);
	QCPP_CALL(551771, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:114
void ad_dcrossbow_standA11 ()
{
	QCPP_ENTERF(13215, 2);
	// void() ad_dcrossbow_standA11 =[ $standA11, ad_dcrossbow_standA12 ] {ad_ai_stand();};
	QCPP_STATE(20.0f, G->ad_dcrossbow_standA12);
	QCPP_CALL(551774, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:115
void ad_dcrossbow_standA12 ()
{
	QCPP_ENTERF(13216, 2);
	// void() ad_dcrossbow_standA12 =[ $standA12, ad_dcrossbow_standA13 ] {ad_ai_stand();};
	QCPP_STATE(21.0f, G->ad_dcrossbow_standA13);
	QCPP_CALL(551777, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:116
void ad_dcrossbow_standA13 ()
{
	QCPP_ENTERF(13217, 2);
	// void() ad_dcrossbow_standA13 =[ $standA13, ad_dcrossbow_standA14 ] {ad_ai_stand();};
	QCPP_STATE(22.0f, G->ad_dcrossbow_standA14);
	QCPP_CALL(551780, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:117
void ad_dcrossbow_standA14 ()
{
	QCPP_ENTERF(13218, 2);
	// void() ad_dcrossbow_standA14 =[ $standA14, ad_dcrossbow_standA15 ] {ad_ai_stand();};
	QCPP_STATE(23.0f, G->ad_dcrossbow_standA15);
	QCPP_CALL(551783, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:118
void ad_dcrossbow_standA15 ()
{
	QCPP_ENTERF(13219, 2);
	// void() ad_dcrossbow_standA15 =[ $standA15, ad_dcrossbow_standA16 ] {ad_ai_stand();};
	QCPP_STATE(24.0f, G->ad_dcrossbow_standA16);
	QCPP_CALL(551786, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:119
void ad_dcrossbow_standA16 ()
{
	QCPP_ENTERF(13220, 2);
	// void() ad_dcrossbow_standA16 =[ $standA16, ad_dcrossbow_standA17 ] {ad_ai_stand();};
	QCPP_STATE(25.0f, G->ad_dcrossbow_standA17);
	QCPP_CALL(551789, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:120
void ad_dcrossbow_standA17 ()
{
	QCPP_ENTERF(13221, 2);
	// void() ad_dcrossbow_standA17 =[ $standA17, ad_dcrossbow_standA18 ] {ad_ai_stand();};
	QCPP_STATE(26.0f, G->ad_dcrossbow_standA18);
	QCPP_CALL(551792, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:121
void ad_dcrossbow_standA18 ()
{
	QCPP_ENTERF(13222, 2);
	// void() ad_dcrossbow_standA18 =[ $standA18, ad_dcrossbow_standA19 ] {ad_ai_stand();};
	QCPP_STATE(27.0f, G->ad_dcrossbow_standA19);
	QCPP_CALL(551795, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:122
void ad_dcrossbow_standA19 ()
{
	QCPP_ENTERF(13223, 2);
	// void() ad_dcrossbow_standA19 =[ $standA19, ad_dcrossbow_standA20 ] {ad_ai_stand();};
	QCPP_STATE(28.0f, G->ad_dcrossbow_standA20);
	QCPP_CALL(551798, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:123
void ad_dcrossbow_standA20 ()
{
	QCPP_ENTERF(13224, 2);
	// void() ad_dcrossbow_standA20 =[ $standA20, ad_dcrossbow_standA21 ] {ad_ai_stand();};
	QCPP_STATE(29.0f, G->ad_dcrossbow_standA21);
	QCPP_CALL(551801, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:124
void ad_dcrossbow_standA21 ()
{
	QCPP_ENTERF(13225, 2);
	// void() ad_dcrossbow_standA21 =[ $standA21, ad_dcrossbow_standA22 ] {ad_ai_stand();};
	QCPP_STATE(30.0f, G->ad_dcrossbow_standA22);
	QCPP_CALL(551804, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:125
void ad_dcrossbow_standA22 ()
{
	QCPP_ENTERF(13226, 2);
	// void() ad_dcrossbow_standA22 =[ $standA22, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	QCPP_STATE(31.0f, G->ad_dcrossbow_stand1);
	QCPP_CALL(551807, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:128
void ad_dcrossbow_standB1 ()
{
	QCPP_ENTERF(13227, 2);
	// void() ad_dcrossbow_standB1 =[ $standB1, ad_dcrossbow_standB2 ] {ad_ai_stand();};
	QCPP_STATE(32.0f, G->ad_dcrossbow_standB2);
	QCPP_CALL(551810, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:129
void ad_dcrossbow_standB2 ()
{
	QCPP_ENTERF(13228, 2);
	// void() ad_dcrossbow_standB2 =[ $standB2, ad_dcrossbow_standB3 ] {ad_ai_stand();};
	QCPP_STATE(33.0f, G->ad_dcrossbow_standB3);
	QCPP_CALL(551813, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:130
void ad_dcrossbow_standB3 ()
{
	QCPP_ENTERF(13229, 2);
	// void() ad_dcrossbow_standB3 =[ $standB3, ad_dcrossbow_standB4 ] {ad_ai_stand();};
	QCPP_STATE(34.0f, G->ad_dcrossbow_standB4);
	QCPP_CALL(551816, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:131
void ad_dcrossbow_standB4 ()
{
	QCPP_ENTERF(13230, 2);
	// void() ad_dcrossbow_standB4 =[ $standB4, ad_dcrossbow_standB5 ] {ad_ai_stand();};
	QCPP_STATE(35.0f, G->ad_dcrossbow_standB5);
	QCPP_CALL(551819, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:132
void ad_dcrossbow_standB5 ()
{
	QCPP_ENTERF(13231, 2);
	// void() ad_dcrossbow_standB5 =[ $standB5, ad_dcrossbow_standB6 ] {ad_ai_stand();};
	QCPP_STATE(36.0f, G->ad_dcrossbow_standB6);
	QCPP_CALL(551822, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:133
void ad_dcrossbow_standB6 ()
{
	QCPP_ENTERF(13232, 2);
	// void() ad_dcrossbow_standB6 =[ $standB6, ad_dcrossbow_standB7 ] {ad_ai_stand();};
	QCPP_STATE(37.0f, G->ad_dcrossbow_standB7);
	QCPP_CALL(551825, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:134
void ad_dcrossbow_standB7 ()
{
	QCPP_ENTERF(13233, 2);
	// void() ad_dcrossbow_standB7 =[ $standB7, ad_dcrossbow_standB8 ] {ad_ai_stand();};
	QCPP_STATE(38.0f, G->ad_dcrossbow_standB8);
	QCPP_CALL(551828, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:135
void ad_dcrossbow_standB8 ()
{
	QCPP_ENTERF(13234, 2);
	// void() ad_dcrossbow_standB8 =[ $standB8, ad_dcrossbow_standB9 ] {ad_ai_stand();};
	QCPP_STATE(39.0f, G->ad_dcrossbow_standB9);
	QCPP_CALL(551831, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:136
void ad_dcrossbow_standB9 ()
{
	QCPP_ENTERF(13235, 2);
	// void() ad_dcrossbow_standB9 =[ $standB9, ad_dcrossbow_standB10 ] {ad_ai_stand();};
	QCPP_STATE(40.0f, G->ad_dcrossbow_standB10);
	QCPP_CALL(551834, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:137
void ad_dcrossbow_standB10 ()
{
	QCPP_ENTERF(13236, 2);
	// void() ad_dcrossbow_standB10 =[ $standB10, ad_dcrossbow_standB11 ] {ad_ai_stand();};
	QCPP_STATE(41.0f, G->ad_dcrossbow_standB11);
	QCPP_CALL(551837, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:138
void ad_dcrossbow_standB11 ()
{
	QCPP_ENTERF(13237, 2);
	// void() ad_dcrossbow_standB11 =[ $standB11, ad_dcrossbow_standB12 ] {ad_ai_stand();};
	QCPP_STATE(42.0f, G->ad_dcrossbow_standB12);
	QCPP_CALL(551840, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:139
void ad_dcrossbow_standB12 ()
{
	QCPP_ENTERF(13238, 2);
	// void() ad_dcrossbow_standB12 =[ $standB12, ad_dcrossbow_standB13 ] {ad_ai_stand();};
	QCPP_STATE(43.0f, G->ad_dcrossbow_standB13);
	QCPP_CALL(551843, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:140
void ad_dcrossbow_standB13 ()
{
	QCPP_ENTERF(13239, 2);
	// void() ad_dcrossbow_standB13 =[ $standB13, ad_dcrossbow_standB14 ] {ad_ai_stand();};
	QCPP_STATE(44.0f, G->ad_dcrossbow_standB14);
	QCPP_CALL(551846, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:141
void ad_dcrossbow_standB14 ()
{
	QCPP_ENTERF(13240, 2);
	// void() ad_dcrossbow_standB14 =[ $standB14, ad_dcrossbow_standB15 ] {ad_ai_stand();};
	QCPP_STATE(45.0f, G->ad_dcrossbow_standB15);
	QCPP_CALL(551849, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:142
void ad_dcrossbow_standB15 ()
{
	QCPP_ENTERF(13241, 2);
	// void() ad_dcrossbow_standB15 =[ $standB15, ad_dcrossbow_standB16 ] {ad_ai_stand();};
	QCPP_STATE(46.0f, G->ad_dcrossbow_standB16);
	QCPP_CALL(551852, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:143
void ad_dcrossbow_standB16 ()
{
	QCPP_ENTERF(13242, 2);
	// void() ad_dcrossbow_standB16 =[ $standB16, ad_dcrossbow_standB17 ] {ad_ai_stand();};
	QCPP_STATE(47.0f, G->ad_dcrossbow_standB17);
	QCPP_CALL(551855, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:144
void ad_dcrossbow_standB17 ()
{
	QCPP_ENTERF(13243, 2);
	// void() ad_dcrossbow_standB17 =[ $standB17, ad_dcrossbow_standB18 ] {ad_ai_stand();};
	QCPP_STATE(48.0f, G->ad_dcrossbow_standB18);
	QCPP_CALL(551858, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:145
void ad_dcrossbow_standB18 ()
{
	QCPP_ENTERF(13244, 2);
	// void() ad_dcrossbow_standB18 =[ $standB18, ad_dcrossbow_standB19 ] {ad_ai_stand();};
	QCPP_STATE(49.0f, G->ad_dcrossbow_standB19);
	QCPP_CALL(551861, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:146
void ad_dcrossbow_standB19 ()
{
	QCPP_ENTERF(13245, 2);
	// void() ad_dcrossbow_standB19 =[ $standB19, ad_dcrossbow_standB20 ] {ad_ai_stand();};
	QCPP_STATE(50.0f, G->ad_dcrossbow_standB20);
	QCPP_CALL(551864, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:147
void ad_dcrossbow_standB20 ()
{
	QCPP_ENTERF(13246, 2);
	// void() ad_dcrossbow_standB20 =[ $standB20, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	QCPP_STATE(51.0f, G->ad_dcrossbow_stand1);
	QCPP_CALL(551867, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:150
void ad_dcrossbow_standC1 ()
{
	QCPP_ENTERF(13247, 2);
	// void() ad_dcrossbow_standC1 =[ $tready1, ad_dcrossbow_standC2 ] {ad_ai_stand();};
	QCPP_STATE(161.0f, G->ad_dcrossbow_standC2);
	QCPP_CALL(551870, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:151
void ad_dcrossbow_standC2 ()
{
	QCPP_ENTERF(13248, 2);
	// void() ad_dcrossbow_standC2 =[ $tready2, ad_dcrossbow_standC3 ] {ad_ai_stand();};
	QCPP_STATE(162.0f, G->ad_dcrossbow_standC3);
	QCPP_CALL(551873, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:152
void ad_dcrossbow_standC3 ()
{
	QCPP_ENTERF(13249, 2);
	// void() ad_dcrossbow_standC3 =[ $tready3, ad_dcrossbow_standC4 ] {ad_ai_stand();};
	QCPP_STATE(163.0f, G->ad_dcrossbow_standC4);
	QCPP_CALL(551876, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:153
void ad_dcrossbow_standC4 ()
{
	QCPP_ENTERF(13250, 2);
	// void() ad_dcrossbow_standC4 =[ $tready4, ad_dcrossbow_standC5 ] {ad_ai_stand();};
	QCPP_STATE(164.0f, G->ad_dcrossbow_standC5);
	QCPP_CALL(551879, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:154
void ad_dcrossbow_standC5 ()
{
	QCPP_ENTERF(13251, 2);
	// void() ad_dcrossbow_standC5 =[ $tready5, ad_dcrossbow_standC6 ] {ad_ai_stand();};
	QCPP_STATE(165.0f, G->ad_dcrossbow_standC6);
	QCPP_CALL(551882, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:155
void ad_dcrossbow_standC6 ()
{
	QCPP_ENTERF(13252, 2);
	// void() ad_dcrossbow_standC6 =[ $tready6, ad_dcrossbow_standC7 ] {ad_ai_stand();};
	QCPP_STATE(166.0f, G->ad_dcrossbow_standC7);
	QCPP_CALL(551885, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:156
void ad_dcrossbow_standC7 ()
{
	QCPP_ENTERF(13253, 2);
	// void() ad_dcrossbow_standC7 =[ $tready7, ad_dcrossbow_standC8 ] {ad_ai_stand();};
	QCPP_STATE(167.0f, G->ad_dcrossbow_standC8);
	QCPP_CALL(551888, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:157
void ad_dcrossbow_standC8 ()
{
	QCPP_ENTERF(13254, 2);
	// void() ad_dcrossbow_standC8 =[ $thold1, ad_dcrossbow_standC9 ] {ad_ai_stand();};
	QCPP_STATE(168.0f, G->ad_dcrossbow_standC9);
	QCPP_CALL(551891, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:158
void ad_dcrossbow_standC9 ()
{
	QCPP_ENTERF(13255, 2);
	// void() ad_dcrossbow_standC9 =[ $thold2, ad_dcrossbow_standC10 ] {ad_ai_stand();};
	QCPP_STATE(169.0f, G->ad_dcrossbow_standC10);
	QCPP_CALL(551894, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:159
void ad_dcrossbow_standC10 ()
{
	QCPP_ENTERF(13256, 2);
	// void() ad_dcrossbow_standC10 =[ $thold3, ad_dcrossbow_standC11 ] {ad_ai_stand();};
	QCPP_STATE(170.0f, G->ad_dcrossbow_standC11);
	QCPP_CALL(551897, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:160
void ad_dcrossbow_standC11 ()
{
	QCPP_ENTERF(13257, 2);
	// void() ad_dcrossbow_standC11 =[ $thold4, ad_dcrossbow_standC12 ] {ad_ai_stand();};
	QCPP_STATE(171.0f, G->ad_dcrossbow_standC12);
	QCPP_CALL(551900, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:161
void ad_dcrossbow_standC12 ()
{
	QCPP_ENTERF(13258, 2);
	// void() ad_dcrossbow_standC12 =[ $thold5, ad_dcrossbow_standC13 ] {ad_ai_stand();};
	QCPP_STATE(172.0f, G->ad_dcrossbow_standC13);
	QCPP_CALL(551903, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:162
void ad_dcrossbow_standC13 ()
{
	QCPP_ENTERF(13259, 2);
	// void() ad_dcrossbow_standC13 =[ $thold6, ad_dcrossbow_standC14 ] {ad_ai_stand();};
	QCPP_STATE(173.0f, G->ad_dcrossbow_standC14);
	QCPP_CALL(551906, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:163
void ad_dcrossbow_standC14 ()
{
	QCPP_ENTERF(13260, 2);
	// void() ad_dcrossbow_standC14 =[ $tstop1, ad_dcrossbow_standC15 ] {ad_ai_stand();};
	QCPP_STATE(193.0f, G->ad_dcrossbow_standC15);
	QCPP_CALL(551909, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:164
void ad_dcrossbow_standC15 ()
{
	QCPP_ENTERF(13261, 2);
	// void() ad_dcrossbow_standC15 =[ $tstop2, ad_dcrossbow_standC16 ] {ad_ai_stand();};
	QCPP_STATE(194.0f, G->ad_dcrossbow_standC16);
	QCPP_CALL(551912, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:165
void ad_dcrossbow_standC16 ()
{
	QCPP_ENTERF(13262, 2);
	// void() ad_dcrossbow_standC16 =[ $tstop3, ad_dcrossbow_standC17 ] {ad_ai_stand();};
	QCPP_STATE(195.0f, G->ad_dcrossbow_standC17);
	QCPP_CALL(551915, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:166
void ad_dcrossbow_standC17 ()
{
	QCPP_ENTERF(13263, 2);
	// void() ad_dcrossbow_standC17 =[ $tstop4, ad_dcrossbow_standC18 ] {ad_ai_stand();};
	QCPP_STATE(196.0f, G->ad_dcrossbow_standC18);
	QCPP_CALL(551918, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:167
void ad_dcrossbow_standC18 ()
{
	QCPP_ENTERF(13264, 2);
	// void() ad_dcrossbow_standC18 =[ $tstop5, ad_dcrossbow_standC19 ] {ad_ai_stand();};
	QCPP_STATE(197.0f, G->ad_dcrossbow_standC19);
	QCPP_CALL(551921, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:168
void ad_dcrossbow_standC19 ()
{
	QCPP_ENTERF(13265, 2);
	// void() ad_dcrossbow_standC19 =[ $tstop6, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	QCPP_STATE(198.0f, G->ad_dcrossbow_stand1);
	QCPP_CALL(551924, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:171
void ad_dcrossbow_standD1 ()
{
	QCPP_ENTERF(13266, 2);
	// void() ad_dcrossbow_standD1 =[ $standD1, ad_dcrossbow_standD2 ] {ad_ai_stand();};
	QCPP_STATE(52.0f, G->ad_dcrossbow_standD2);
	QCPP_CALL(551927, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:172
void ad_dcrossbow_standD2 ()
{
	QCPP_ENTERF(13267, 2);
	// void() ad_dcrossbow_standD2 =[ $standD2, ad_dcrossbow_standD3 ] {ad_ai_stand();};
	QCPP_STATE(53.0f, G->ad_dcrossbow_standD3);
	QCPP_CALL(551930, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:173
void ad_dcrossbow_standD3 ()
{
	QCPP_ENTERF(13268, 2);
	// void() ad_dcrossbow_standD3 =[ $standD3, ad_dcrossbow_standD4 ] {ad_ai_stand();};
	QCPP_STATE(54.0f, G->ad_dcrossbow_standD4);
	QCPP_CALL(551933, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:174
void ad_dcrossbow_standD4 ()
{
	QCPP_ENTERF(13269, 2);
	// void() ad_dcrossbow_standD4 =[ $standD4, ad_dcrossbow_standD5 ] {ad_ai_stand();};
	QCPP_STATE(55.0f, G->ad_dcrossbow_standD5);
	QCPP_CALL(551936, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:175
void ad_dcrossbow_standD5 ()
{
	QCPP_ENTERF(13270, 2);
	// void() ad_dcrossbow_standD5 =[ $standD5, ad_dcrossbow_standD6 ] {ad_ai_stand();};
	QCPP_STATE(56.0f, G->ad_dcrossbow_standD6);
	QCPP_CALL(551939, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:176
void ad_dcrossbow_standD6 ()
{
	QCPP_ENTERF(13271, 2);
	// void() ad_dcrossbow_standD6 =[ $standD6, ad_dcrossbow_standD7 ] {ad_ai_stand();};
	QCPP_STATE(57.0f, G->ad_dcrossbow_standD7);
	QCPP_CALL(551942, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:177
void ad_dcrossbow_standD7 ()
{
	QCPP_ENTERF(13272, 2);
	// void() ad_dcrossbow_standD7 =[ $standD7, ad_dcrossbow_standD8 ] {ad_ai_stand();};
	QCPP_STATE(58.0f, G->ad_dcrossbow_standD8);
	QCPP_CALL(551945, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:178
void ad_dcrossbow_standD8 ()
{
	QCPP_ENTERF(13273, 2);
	// void() ad_dcrossbow_standD8 =[ $standD8, ad_dcrossbow_standD9 ] {ad_ai_stand();};
	QCPP_STATE(59.0f, G->ad_dcrossbow_standD9);
	QCPP_CALL(551948, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:179
void ad_dcrossbow_standD9 ()
{
	QCPP_ENTERF(13274, 2);
	// void() ad_dcrossbow_standD9 =[ $standD9, ad_dcrossbow_standD10 ] {ad_ai_stand();};
	QCPP_STATE(60.0f, G->ad_dcrossbow_standD10);
	QCPP_CALL(551951, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:180
void ad_dcrossbow_standD10 ()
{
	QCPP_ENTERF(13275, 2);
	// void() ad_dcrossbow_standD10 =[ $standD10, ad_dcrossbow_standD11 ] {ad_ai_stand();};
	QCPP_STATE(61.0f, G->ad_dcrossbow_standD11);
	QCPP_CALL(551954, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:181
void ad_dcrossbow_standD11 ()
{
	QCPP_ENTERF(13276, 2);
	// void() ad_dcrossbow_standD11 =[ $standD11, ad_dcrossbow_standD12 ] {ad_ai_stand();};
	QCPP_STATE(62.0f, G->ad_dcrossbow_standD12);
	QCPP_CALL(551957, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:182
void ad_dcrossbow_standD12 ()
{
	QCPP_ENTERF(13277, 2);
	// void() ad_dcrossbow_standD12 =[ $standD12, ad_dcrossbow_standD13 ] {ad_ai_stand();};
	QCPP_STATE(63.0f, G->ad_dcrossbow_standD13);
	QCPP_CALL(551960, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:183
void ad_dcrossbow_standD13 ()
{
	QCPP_ENTERF(13278, 2);
	// void() ad_dcrossbow_standD13 =[ $standD13, ad_dcrossbow_standD14 ] {ad_ai_stand();};
	QCPP_STATE(64.0f, G->ad_dcrossbow_standD14);
	QCPP_CALL(551963, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:184
void ad_dcrossbow_standD14 ()
{
	QCPP_ENTERF(13279, 2);
	// void() ad_dcrossbow_standD14 =[ $standD14, ad_dcrossbow_standD15 ] {ad_ai_stand();};
	QCPP_STATE(65.0f, G->ad_dcrossbow_standD15);
	QCPP_CALL(551966, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:185
void ad_dcrossbow_standD15 ()
{
	QCPP_ENTERF(13280, 2);
	// void() ad_dcrossbow_standD15 =[ $standD15, ad_dcrossbow_standD16 ] {ad_ai_stand();};
	QCPP_STATE(66.0f, G->ad_dcrossbow_standD16);
	QCPP_CALL(551969, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:186
void ad_dcrossbow_standD16 ()
{
	QCPP_ENTERF(13281, 2);
	// void() ad_dcrossbow_standD16 =[ $standD16, ad_dcrossbow_standD17 ] {ad_ai_stand();};
	QCPP_STATE(67.0f, G->ad_dcrossbow_standD17);
	QCPP_CALL(551972, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:187
void ad_dcrossbow_standD17 ()
{
	QCPP_ENTERF(13282, 2);
	// void() ad_dcrossbow_standD17 =[ $standD17, ad_dcrossbow_standD18 ] {ad_ai_stand();};
	QCPP_STATE(68.0f, G->ad_dcrossbow_standD18);
	QCPP_CALL(551975, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:188
void ad_dcrossbow_standD18 ()
{
	QCPP_ENTERF(13283, 2);
	// void() ad_dcrossbow_standD18 =[ $standD18, ad_dcrossbow_standD19 ] {ad_ai_stand();};
	QCPP_STATE(69.0f, G->ad_dcrossbow_standD19);
	QCPP_CALL(551978, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:189
void ad_dcrossbow_standD19 ()
{
	QCPP_ENTERF(13284, 2);
	// void() ad_dcrossbow_standD19 =[ $standD19, ad_dcrossbow_standD20 ] {ad_ai_stand();};
	QCPP_STATE(70.0f, G->ad_dcrossbow_standD20);
	QCPP_CALL(551981, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:190
void ad_dcrossbow_standD20 ()
{
	QCPP_ENTERF(13285, 2);
	// void() ad_dcrossbow_standD20 =[ $standD20, ad_dcrossbow_standD21 ] {ad_ai_stand();};
	QCPP_STATE(71.0f, G->ad_dcrossbow_standD21);
	QCPP_CALL(551984, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:191
void ad_dcrossbow_standD21 ()
{
	QCPP_ENTERF(13286, 2);
	// void() ad_dcrossbow_standD21 =[ $standD21, ad_dcrossbow_standD22 ] {ad_ai_stand();};
	QCPP_STATE(72.0f, G->ad_dcrossbow_standD22);
	QCPP_CALL(551987, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:192
void ad_dcrossbow_standD22 ()
{
	QCPP_ENTERF(13287, 2);
	// void() ad_dcrossbow_standD22 =[ $standD22, ad_dcrossbow_standD23 ] {ad_ai_stand();};
	QCPP_STATE(73.0f, G->ad_dcrossbow_standD23);
	QCPP_CALL(551990, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:193
void ad_dcrossbow_standD23 ()
{
	QCPP_ENTERF(13288, 2);
	// void() ad_dcrossbow_standD23 =[ $standD23, ad_dcrossbow_standD24 ] {ad_ai_stand();};
	QCPP_STATE(74.0f, G->ad_dcrossbow_standD24);
	QCPP_CALL(551993, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:194
void ad_dcrossbow_standD24 ()
{
	QCPP_ENTERF(13289, 2);
	// void() ad_dcrossbow_standD24 =[ $standD24, ad_dcrossbow_standD25 ] {ad_ai_stand();};
	QCPP_STATE(75.0f, G->ad_dcrossbow_standD25);
	QCPP_CALL(551996, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:195
void ad_dcrossbow_standD25 ()
{
	QCPP_ENTERF(13290, 2);
	// void() ad_dcrossbow_standD25 =[ $standD25, ad_dcrossbow_standD26 ] {ad_ai_stand();};
	QCPP_STATE(76.0f, G->ad_dcrossbow_standD26);
	QCPP_CALL(551999, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:196
void ad_dcrossbow_standD26 ()
{
	QCPP_ENTERF(13291, 2);
	// void() ad_dcrossbow_standD26 =[ $standD26, ad_dcrossbow_standD27 ] {ad_ai_stand();};
	QCPP_STATE(77.0f, G->ad_dcrossbow_standD27);
	QCPP_CALL(552002, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:197
void ad_dcrossbow_standD27 ()
{
	QCPP_ENTERF(13292, 2);
	// void() ad_dcrossbow_standD27 =[ $standD27, ad_dcrossbow_standD28 ] {ad_ai_stand();};
	QCPP_STATE(78.0f, G->ad_dcrossbow_standD28);
	QCPP_CALL(552005, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:198
void ad_dcrossbow_standD28 ()
{
	QCPP_ENTERF(13293, 2);
	// void() ad_dcrossbow_standD28 =[ $standD28, ad_dcrossbow_standD29 ] {ad_ai_stand();};
	QCPP_STATE(79.0f, G->ad_dcrossbow_standD29);
	QCPP_CALL(552008, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:199
void ad_dcrossbow_standD29 ()
{
	QCPP_ENTERF(13294, 2);
	// void() ad_dcrossbow_standD29 =[ $standD29, ad_dcrossbow_standD30 ] {ad_ai_stand();};
	QCPP_STATE(80.0f, G->ad_dcrossbow_standD30);
	QCPP_CALL(552011, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:200
void ad_dcrossbow_standD30 ()
{
	QCPP_ENTERF(13295, 2);
	// void() ad_dcrossbow_standD30 =[ $standD30, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	QCPP_STATE(81.0f, G->ad_dcrossbow_stand1);
	QCPP_CALL(552014, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:203
void ad_dcrossbow_standE1 ()
{
	QCPP_ENTERF(13296, 2);
	// void() ad_dcrossbow_standE1 =[ $standE1, ad_dcrossbow_standE2 ] {ad_ai_stand();};
	QCPP_STATE(82.0f, G->ad_dcrossbow_standE2);
	QCPP_CALL(552017, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:204
void ad_dcrossbow_standE2 ()
{
	QCPP_ENTERF(13297, 2);
	// void() ad_dcrossbow_standE2 =[ $standE2, ad_dcrossbow_standE3 ] {ad_ai_stand();};
	QCPP_STATE(83.0f, G->ad_dcrossbow_standE3);
	QCPP_CALL(552020, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:205
void ad_dcrossbow_standE3 ()
{
	QCPP_ENTERF(13298, 2);
	// void() ad_dcrossbow_standE3 =[ $standE3, ad_dcrossbow_standE4 ] {ad_ai_stand();};
	QCPP_STATE(84.0f, G->ad_dcrossbow_standE4);
	QCPP_CALL(552023, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:206
void ad_dcrossbow_standE4 ()
{
	QCPP_ENTERF(13299, 2);
	// void() ad_dcrossbow_standE4 =[ $standE4, ad_dcrossbow_standE5 ] {ad_ai_stand();};
	QCPP_STATE(85.0f, G->ad_dcrossbow_standE5);
	QCPP_CALL(552026, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:207
void ad_dcrossbow_standE5 ()
{
	QCPP_ENTERF(13300, 2);
	// void() ad_dcrossbow_standE5 =[ $standE5, ad_dcrossbow_standE6 ] {ad_ai_stand();};
	QCPP_STATE(86.0f, G->ad_dcrossbow_standE6);
	QCPP_CALL(552029, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:208
void ad_dcrossbow_standE6 ()
{
	QCPP_ENTERF(13301, 2);
	// void() ad_dcrossbow_standE6 =[ $standE6, ad_dcrossbow_standE7 ] {ad_ai_stand();};
	QCPP_STATE(87.0f, G->ad_dcrossbow_standE7);
	QCPP_CALL(552032, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:209
void ad_dcrossbow_standE7 ()
{
	QCPP_ENTERF(13302, 2);
	// void() ad_dcrossbow_standE7 =[ $standE7, ad_dcrossbow_standE8 ] {ad_ai_stand();};
	QCPP_STATE(88.0f, G->ad_dcrossbow_standE8);
	QCPP_CALL(552035, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:210
void ad_dcrossbow_standE8 ()
{
	QCPP_ENTERF(13303, 2);
	// void() ad_dcrossbow_standE8 =[ $standE8, ad_dcrossbow_standE9 ] {ad_ai_stand();};
	QCPP_STATE(89.0f, G->ad_dcrossbow_standE9);
	QCPP_CALL(552038, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:211
void ad_dcrossbow_standE9 ()
{
	QCPP_ENTERF(13304, 2);
	// void() ad_dcrossbow_standE9 =[ $standE9, ad_dcrossbow_standE10 ] {ad_ai_stand();};
	QCPP_STATE(90.0f, G->ad_dcrossbow_standE10);
	QCPP_CALL(552041, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:212
void ad_dcrossbow_standE10 ()
{
	QCPP_ENTERF(13305, 2);
	// void() ad_dcrossbow_standE10 =[ $standE10, ad_dcrossbow_standE11 ] {ad_ai_stand();};
	QCPP_STATE(91.0f, G->ad_dcrossbow_standE11);
	QCPP_CALL(552044, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:213
void ad_dcrossbow_standE11 ()
{
	QCPP_ENTERF(13306, 2);
	// void() ad_dcrossbow_standE11 =[ $standE11, ad_dcrossbow_standE12 ] {ad_ai_stand();};
	QCPP_STATE(92.0f, G->ad_dcrossbow_standE12);
	QCPP_CALL(552047, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:214
void ad_dcrossbow_standE12 ()
{
	QCPP_ENTERF(13307, 2);
	// void() ad_dcrossbow_standE12 =[ $standE12, ad_dcrossbow_standE13 ] {ad_ai_stand();};
	QCPP_STATE(93.0f, G->ad_dcrossbow_standE13);
	QCPP_CALL(552050, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:215
void ad_dcrossbow_standE13 ()
{
	QCPP_ENTERF(13308, 2);
	// void() ad_dcrossbow_standE13 =[ $standE13, ad_dcrossbow_standE14 ] {ad_ai_stand();};
	QCPP_STATE(94.0f, G->ad_dcrossbow_standE14);
	QCPP_CALL(552053, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:216
void ad_dcrossbow_standE14 ()
{
	QCPP_ENTERF(13309, 2);
	// void() ad_dcrossbow_standE14 =[ $standE14, ad_dcrossbow_standE15 ] {ad_ai_stand();};
	QCPP_STATE(95.0f, G->ad_dcrossbow_standE15);
	QCPP_CALL(552056, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:217
void ad_dcrossbow_standE15 ()
{
	QCPP_ENTERF(13310, 2);
	// void() ad_dcrossbow_standE15 =[ $standE15, ad_dcrossbow_standE16 ] {ad_ai_stand();};
	QCPP_STATE(96.0f, G->ad_dcrossbow_standE16);
	QCPP_CALL(552059, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:218
void ad_dcrossbow_standE16 ()
{
	QCPP_ENTERF(13311, 2);
	// void() ad_dcrossbow_standE16 =[ $standE16, ad_dcrossbow_standE17 ] {ad_ai_stand();};
	QCPP_STATE(97.0f, G->ad_dcrossbow_standE17);
	QCPP_CALL(552062, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:219
void ad_dcrossbow_standE17 ()
{
	QCPP_ENTERF(13312, 2);
	// void() ad_dcrossbow_standE17 =[ $standE17, ad_dcrossbow_standE18 ] {ad_ai_stand();};
	QCPP_STATE(98.0f, G->ad_dcrossbow_standE18);
	QCPP_CALL(552065, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:220
void ad_dcrossbow_standE18 ()
{
	QCPP_ENTERF(13313, 2);
	// void() ad_dcrossbow_standE18 =[ $standE18, ad_dcrossbow_standE19 ] {ad_ai_stand();};
	QCPP_STATE(99.0f, G->ad_dcrossbow_standE19);
	QCPP_CALL(552068, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:221
void ad_dcrossbow_standE19 ()
{
	QCPP_ENTERF(13314, 2);
	// void() ad_dcrossbow_standE19 =[ $standE19, ad_dcrossbow_standE20 ] {ad_ai_stand();};
	QCPP_STATE(100.0f, G->ad_dcrossbow_standE20);
	QCPP_CALL(552071, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:222
void ad_dcrossbow_standE20 ()
{
	QCPP_ENTERF(13315, 2);
	// void() ad_dcrossbow_standE20 =[ $standE20, ad_dcrossbow_standE21 ] {ad_ai_stand();};
	QCPP_STATE(101.0f, G->ad_dcrossbow_standE21);
	QCPP_CALL(552074, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:223
void ad_dcrossbow_standE21 ()
{
	QCPP_ENTERF(13316, 2);
	// void() ad_dcrossbow_standE21 =[ $standE21, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	QCPP_STATE(102.0f, G->ad_dcrossbow_stand1);
	QCPP_CALL(552077, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:226
void ad_dcrossbow_standF1 ()
{
	QCPP_ENTERF(13317, 2);
	// void() ad_dcrossbow_standF1 =[ $standF1, ad_dcrossbow_standF2 ] {ad_ai_stand();};
	QCPP_STATE(103.0f, G->ad_dcrossbow_standF2);
	QCPP_CALL(552080, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:227
void ad_dcrossbow_standF2 ()
{
	QCPP_ENTERF(13318, 2);
	// void() ad_dcrossbow_standF2 =[ $standF2, ad_dcrossbow_standF3 ] {ad_ai_stand();};
	QCPP_STATE(104.0f, G->ad_dcrossbow_standF3);
	QCPP_CALL(552083, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:228
void ad_dcrossbow_standF3 ()
{
	QCPP_ENTERF(13319, 2);
	// void() ad_dcrossbow_standF3 =[ $standF3, ad_dcrossbow_standF4 ] {ad_ai_stand();};
	QCPP_STATE(105.0f, G->ad_dcrossbow_standF4);
	QCPP_CALL(552086, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:229
void ad_dcrossbow_standF4 ()
{
	QCPP_ENTERF(13320, 2);
	// void() ad_dcrossbow_standF4 =[ $standF4, ad_dcrossbow_standF5 ] {ad_ai_stand();};
	QCPP_STATE(106.0f, G->ad_dcrossbow_standF5);
	QCPP_CALL(552089, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:230
void ad_dcrossbow_standF5 ()
{
	QCPP_ENTERF(13321, 2);
	// void() ad_dcrossbow_standF5 =[ $standF5, ad_dcrossbow_standF6 ] {ad_ai_stand();};
	QCPP_STATE(107.0f, G->ad_dcrossbow_standF6);
	QCPP_CALL(552092, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:231
void ad_dcrossbow_standF6 ()
{
	QCPP_ENTERF(13322, 2);
	// void() ad_dcrossbow_standF6 =[ $standF6, ad_dcrossbow_standF7 ] {ad_ai_stand();};
	QCPP_STATE(108.0f, G->ad_dcrossbow_standF7);
	QCPP_CALL(552095, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:232
void ad_dcrossbow_standF7 ()
{
	QCPP_ENTERF(13323, 2);
	// void() ad_dcrossbow_standF7 =[ $standF7, ad_dcrossbow_standF8 ] {ad_ai_stand();};
	QCPP_STATE(109.0f, G->ad_dcrossbow_standF8);
	QCPP_CALL(552098, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:233
void ad_dcrossbow_standF8 ()
{
	QCPP_ENTERF(13324, 2);
	// void() ad_dcrossbow_standF8 =[ $standF8, ad_dcrossbow_standF9 ] {ad_ai_stand();};
	QCPP_STATE(110.0f, G->ad_dcrossbow_standF9);
	QCPP_CALL(552101, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:234
void ad_dcrossbow_standF9 ()
{
	QCPP_ENTERF(13325, 2);
	// void() ad_dcrossbow_standF9 =[ $standF9, ad_dcrossbow_standF10 ] {ad_ai_stand();};
	QCPP_STATE(111.0f, G->ad_dcrossbow_standF10);
	QCPP_CALL(552104, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:235
void ad_dcrossbow_standF10 ()
{
	QCPP_ENTERF(13326, 2);
	// void() ad_dcrossbow_standF10 =[ $standF10, ad_dcrossbow_standF11 ] {ad_ai_stand();};
	QCPP_STATE(112.0f, G->ad_dcrossbow_standF11);
	QCPP_CALL(552107, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:236
void ad_dcrossbow_standF11 ()
{
	QCPP_ENTERF(13327, 2);
	// void() ad_dcrossbow_standF11 =[ $standF11, ad_dcrossbow_stand1 ] {ad_ai_stand();};
	QCPP_STATE(113.0f, G->ad_dcrossbow_stand1);
	QCPP_CALL(552110, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:239
void ad_dcrossbow_stand1 ()
{
	QCPP_ENTERF(13328, 2);
	// void() ad_dcrossbow_stand1 =[ $stand1, ad_dcrossbow_stand2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_dcrossbow_stand2);
	QCPP_CALL(552113, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(552114, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:240
void ad_dcrossbow_stand2 ()
{
	QCPP_ENTERF(13329, 2);
	// void() ad_dcrossbow_stand2 =[ $stand2, ad_dcrossbow_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_dcrossbow_stand3);
	QCPP_CALL(552117, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:241
void ad_dcrossbow_stand3 ()
{
	QCPP_ENTERF(13330, 2);
	// void() ad_dcrossbow_stand3 =[ $stand3, ad_dcrossbow_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_dcrossbow_stand4);
	QCPP_CALL(552120, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:242
void ad_dcrossbow_stand4 ()
{
	QCPP_ENTERF(13331, 2);
	// void() ad_dcrossbow_stand4 =[ $stand4, ad_dcrossbow_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_dcrossbow_stand5);
	QCPP_CALL(552123, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:243
void ad_dcrossbow_stand5 ()
{
	QCPP_ENTERF(13332, 2);
	// void() ad_dcrossbow_stand5 =[ $stand5, ad_dcrossbow_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_dcrossbow_stand6);
	QCPP_CALL(552126, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:244
void ad_dcrossbow_stand6 ()
{
	QCPP_ENTERF(13333, 2);
	// void() ad_dcrossbow_stand6 =[ $stand6, ad_dcrossbow_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_dcrossbow_stand7);
	QCPP_CALL(552129, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:245
void ad_dcrossbow_stand7 ()
{
	QCPP_ENTERF(13334, 2);
	// void() ad_dcrossbow_stand7 =[ $stand7, ad_dcrossbow_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_dcrossbow_stand8);
	QCPP_CALL(552132, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:246
void ad_dcrossbow_stand8 ()
{
	QCPP_ENTERF(13335, 2);
	// void() ad_dcrossbow_stand8 =[ $stand8, ad_dcrossbow_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_dcrossbow_stand9);
	QCPP_CALL(552135, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:247
void ad_dcrossbow_stand9 ()
{
	QCPP_ENTERF(13336, 2);
	// void() ad_dcrossbow_stand9 =[ $stand9, ad_dcrossbow_stand10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_dcrossbow_stand10);
	QCPP_CALL(552138, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:248
void ad_dcrossbow_stand10 ()
{
	QCPP_ENTERF(13337, 4);
	// void() ad_dcrossbow_stand10 =[ $stand10, ad_dcrossbow_stand1 ] {
	QCPP_STATE(9.0f, G->ad_dcrossbow_stand1);
	// self.ad_idlebusy = ad_FALSE;
	QSETF(G->self, fld::ad_idlebusy, 552141, 0.0f);
	// if (random() < ad_MON_IDLE_ANIMATION) {
	F(OFS_RETURN) = qbi::random();
	if (F(OFS_RETURN) < G->VR_CARRY_GRIP_WINDOW_)
	{
		// self.ad_idlebusy = ad_TRUE;
		QSETF(G->self, fld::ad_idlebusy, 552146, G->TRUE_);
		// self.lefty = self.lip;
		QSETF(G->self, fld::lefty, 552149, E(G->self)->lip);
		// while (self.lefty == self.lip) { self.lefty = rint(random()*6);}
		for (;;)
		{
			QCPP_LOOP(4);
			if (!(E(G->self)->lefty == E(G->self)->lip)) break;
			F(OFS_RETURN) = qbi::rint(qbi::random() * 6.0f);
			QSETF(G->self, fld::lefty, 552158, F(OFS_RETURN));
		}
		// self.lip = self.lefty;
		QSETF(G->self, fld::lip, 552162, E(G->self)->lefty);
		// if (self.lip < 1) self.think = ad_dcrossbow_standE1;  // Scratch back
		if (E(G->self)->lip < 1.0f)
		{
			QSETI(G->self, fld::think, 552167, G->ad_dcrossbow_standE1);
			// else if (self.lip < 2) self.think = ad_dcrossbow_standD1; // Look at weapon
		}
		else if (E(G->self)->lip < 2.0f)
		{
			QSETI(G->self, fld::think, 552173, G->ad_dcrossbow_standD1);
			// else if (self.lip < 3) self.think = ad_dcrossbow_standC1; // Ready, steady, hold!
		}
		else if (E(G->self)->lip < 3.0f)
		{
			QSETI(G->self, fld::think, 552179, G->ad_dcrossbow_standC1);
			// else if (self.lip < 4) self.think = ad_dcrossbow_standF1; // Dust off crossbow
		}
		else if (E(G->self)->lip < 4.0f)
		{
			QSETI(G->self, fld::think, 552185, G->ad_dcrossbow_standF1);
			// else if (self.lip < 5) self.think = ad_dcrossbow_standA1; // Look around
		}
		else if (E(G->self)->lip < 5.0f)
		{
			QSETI(G->self, fld::think, 552191, G->ad_dcrossbow_standA1);
			// else self.think = ad_dcrossbow_standB1;          // Hold crossbow up
		}
		else
		{
			QSETI(G->self, fld::think, 552194, G->ad_dcrossbow_standB1);
			// ad_ai_stand();
		}
	}
	qc::ad_ai_stand();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:267
void ad_dcrossbow_walk1 ()
{
	QCPP_ENTERF(13338, 2);
	// void() ad_dcrossbow_walk1 =[ $walk1,  ad_dcrossbow_walk2 ] {ad_monster_idle_sound();
	QCPP_STATE(114.0f, G->ad_dcrossbow_walk2);
	qc::ad_monster_idle_sound();
	// self.ad_idlebusy = ad_FALSE; ad_ai_walk(2);};
	QSETF(G->self, fld::ad_idlebusy, 552200, 0.0f);
	qc::ad_ai_walk(2.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:269
void ad_dcrossbow_walk2 ()
{
	QCPP_ENTERF(13339, 3);
	// void() ad_dcrossbow_walk2 =[ $walk2,  ad_dcrossbow_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	QCPP_STATE(115.0f, G->ad_dcrossbow_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(552207, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(552209, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:270
void ad_dcrossbow_walk3 ()
{
	QCPP_ENTERF(13340, 3);
	// void() ad_dcrossbow_walk3 =[ $walk3,  ad_dcrossbow_walk4 ] {ad_ai_walk(5);};
	QCPP_STATE(116.0f, G->ad_dcrossbow_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(552213, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:271
void ad_dcrossbow_walk4 ()
{
	QCPP_ENTERF(13341, 3);
	// void() ad_dcrossbow_walk4 =[ $walk4,  ad_dcrossbow_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(117.0f, G->ad_dcrossbow_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(552217, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:272
void ad_dcrossbow_walk5 ()
{
	QCPP_ENTERF(13342, 3);
	// void() ad_dcrossbow_walk5 =[ $walk5,  ad_dcrossbow_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(118.0f, G->ad_dcrossbow_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(552221, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:273
void ad_dcrossbow_walk6 ()
{
	QCPP_ENTERF(13343, 3);
	// void() ad_dcrossbow_walk6 =[ $walk6,  ad_dcrossbow_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(119.0f, G->ad_dcrossbow_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(552225, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:274
void ad_dcrossbow_walk7 ()
{
	QCPP_ENTERF(13344, 3);
	// void() ad_dcrossbow_walk7 =[ $walk7,  ad_dcrossbow_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(120.0f, G->ad_dcrossbow_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(552229, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:275
void ad_dcrossbow_walk8 ()
{
	QCPP_ENTERF(13345, 3);
	// void() ad_dcrossbow_walk8 =[ $walk8,  ad_dcrossbow_walk9 ] {ad_ai_walk(3); ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(121.0f, G->ad_dcrossbow_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(552233, 1, qct::ad_ai_walk);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(552235, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:276
void ad_dcrossbow_walk9 ()
{
	QCPP_ENTERF(13346, 3);
	// void() ad_dcrossbow_walk9 =[ $walk9,  ad_dcrossbow_walk10] {ad_ai_walk(3);};
	QCPP_STATE(122.0f, G->ad_dcrossbow_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(552239, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:277
void ad_dcrossbow_walk10 ()
{
	QCPP_ENTERF(13347, 3);
	// void() ad_dcrossbow_walk10 =[ $walk10, ad_dcrossbow_walk11] {ad_ai_walk(4);};
	QCPP_STATE(123.0f, G->ad_dcrossbow_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(552243, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:278
void ad_dcrossbow_walk11 ()
{
	QCPP_ENTERF(13348, 3);
	// void() ad_dcrossbow_walk11 =[ $walk11, ad_dcrossbow_walk12 ] {ad_ai_walk(3);};
	QCPP_STATE(124.0f, G->ad_dcrossbow_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(552247, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:279
void ad_dcrossbow_walk12 ()
{
	QCPP_ENTERF(13349, 3);
	// void() ad_dcrossbow_walk12 =[ $walk12, ad_dcrossbow_walk13 ] {ad_ai_walk(4);};
	QCPP_STATE(125.0f, G->ad_dcrossbow_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(552251, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:280
void ad_dcrossbow_walk13 ()
{
	QCPP_ENTERF(13350, 3);
	// void() ad_dcrossbow_walk13 =[ $walk13, ad_dcrossbow_walk14 ] {ad_ai_walk(6);};
	QCPP_STATE(126.0f, G->ad_dcrossbow_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(552255, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:281
void ad_dcrossbow_walk14 ()
{
	QCPP_ENTERF(13351, 3);
	// void() ad_dcrossbow_walk14 =[ $walk14, ad_dcrossbow_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(127.0f, G->ad_dcrossbow_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(552259, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:286
void ad_dcrossbow_run1 ()
{
	QCPP_ENTERF(13352, 2);
	// void() ad_dcrossbow_run1 =[ $run1, ad_dcrossbow_run2 ] { ad_monster_idle_sound();
	QCPP_STATE(128.0f, G->ad_dcrossbow_run2);
	qc::ad_monster_idle_sound();
	// self.ad_idlebusy = ad_FALSE; ad_ai_run (16);};
	QSETF(G->self, fld::ad_idlebusy, 552263, 0.0f);
	qc::ad_ai_run(16.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:288
void ad_dcrossbow_run2 ()
{
	QCPP_ENTERF(13353, 3);
	// void() ad_dcrossbow_run2 =[ $run2, ad_dcrossbow_run3 ] {ad_ai_run(20);};
	QCPP_STATE(129.0f, G->ad_dcrossbow_run3);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(552270, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:289
void ad_dcrossbow_run3 ()
{
	QCPP_ENTERF(13354, 3);
	// void() ad_dcrossbow_run3 =[ $run3, ad_dcrossbow_run4 ] {ad_ai_run(7);};
	QCPP_STATE(130.0f, G->ad_dcrossbow_run4);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(552274, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:290
void ad_dcrossbow_run4 ()
{
	QCPP_ENTERF(13355, 3);
	// void() ad_dcrossbow_run4 =[ $run4, ad_dcrossbow_run5 ] {ad_ai_run(16);};
	QCPP_STATE(131.0f, G->ad_dcrossbow_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(552278, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:291
void ad_dcrossbow_run5 ()
{
	QCPP_ENTERF(13356, 3);
	// void() ad_dcrossbow_run5 =[ $run5, ad_dcrossbow_run6 ] {ad_ai_run(20);};
	QCPP_STATE(132.0f, G->ad_dcrossbow_run6);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(552282, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:292
void ad_dcrossbow_run6 ()
{
	QCPP_ENTERF(13357, 3);
	// void() ad_dcrossbow_run6 =[ $run6, ad_dcrossbow_run1 ] {ad_ai_run(6);};
	QCPP_STATE(133.0f, G->ad_dcrossbow_run1);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(552286, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:297
void ad_dcrossbow_stop1 ()
{
	QCPP_ENTERF(13358, 4);
	// void() ad_dcrossbow_stop1 =[ $tstop1, ad_dcrossbow_stop2 ] {self.ad_weaponstate = ad_CROSS_UP;};
	QCPP_STATE(193.0f, G->ad_dcrossbow_stop2);
	QSETF(G->self, fld::ad_weaponstate, 552289, G->VR_ATT_DAGGER_);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:298
void ad_dcrossbow_stop2 ()
{
	QCPP_ENTERF(13359, 2);
	// void() ad_dcrossbow_stop2 =[ $tstop2, ad_dcrossbow_stop3 ] {};
	QCPP_STATE(194.0f, G->ad_dcrossbow_stop3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:299
void ad_dcrossbow_stop3 ()
{
	QCPP_ENTERF(13360, 2);
	// void() ad_dcrossbow_stop3 =[ $tstop3, ad_dcrossbow_stop4 ] {};
	QCPP_STATE(195.0f, G->ad_dcrossbow_stop4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:300
void ad_dcrossbow_stop4 ()
{
	QCPP_ENTERF(13361, 2);
	// void() ad_dcrossbow_stop4 =[ $tstop4, ad_dcrossbow_stop5 ] {};
	QCPP_STATE(196.0f, G->ad_dcrossbow_stop5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:301
void ad_dcrossbow_stop5 ()
{
	QCPP_ENTERF(13362, 2);
	// void() ad_dcrossbow_stop5 =[ $tstop5, ad_dcrossbow_stop6 ] {};
	QCPP_STATE(197.0f, G->ad_dcrossbow_stop6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:302
void ad_dcrossbow_stop6 ()
{
	QCPP_ENTERF(13363, 2);
	// void() ad_dcrossbow_stop6 =[ $tstop6, ad_dcrossbow_stop7 ] {};
	QCPP_STATE(198.0f, G->ad_dcrossbow_stop7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:303
void ad_dcrossbow_stop7 ()
{
	QCPP_ENTERF(13364, 4);
	// void() ad_dcrossbow_stop7 =[ $tstop7, ad_dcrossbow_run1 ] {self.ad_weaponstate = ad_CROSS_DOWN;};
	QCPP_STATE(199.0f, G->ad_dcrossbow_run1);
	QSETF(G->self, fld::ad_weaponstate, 552303, G->TRUE_);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:307
void ad_dcrossbow_shot ()
{
	QCPP_ENTERF(13365, 3);
	float t0;
	glm::vec3 ad_org, ad_dir, v0;
	// if (VR_AimCone_Wait(ad_dcrossbow_shot, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_dcrossbow_shot, G->TRUE_) != 0.0f;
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
	QSETF(G->self, fld::effects, 552321, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, ad_CHAN_WEAPON, "weapons/crossbow_fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68889, "weapons/crossbow_fire.wav"), 1.0f, G->TRUE_);
	// self.ad_attack_speed = VR_ADKnightBoltSpeed();
	F(OFS_RETURN) = qc::VR_ADKnightBoltSpeed();
	QSETF(G->self, fld::ad_attack_speed, 552330, F(OFS_RETURN));
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// if (self.spawnflags & ad_MON_DCROSSTRACK) ad_dir = normalize(self.ad_attack_track - ad_org);
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		ad_dir = qbi::normalize(E(G->self)->ad_attack_track - ad_org);
		// else ad_dir = normalize(self.enemy.origin - ad_org);
	}
	else
	{
		ad_dir = qbi::normalize(E(E(G->self)->enemy)->origin - ad_org);
		// ad_launch_projectile (ad_org, ad_dir, ad_CT_PROJ_BOLT1, self.ad_attack_speed);
	}
	qc::ad_launch_projectile(ad_org, ad_dir, G->ad_CT_PROJ_BOLT1, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:341
void ad_dcrossbow_fire1 ()
{
	QCPP_ENTERF(13366, 2);
	// void() ad_dcrossbow_fire1 =[ $tfire1, ad_dcrossbow_fire2 ] {ad_dcrossbow_shot();};
	QCPP_STATE(174.0f, G->ad_dcrossbow_fire2);
	QCPP_CALL(552359, 0, qct::ad_dcrossbow_shot);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:342
void ad_dcrossbow_fire2 ()
{
	QCPP_ENTERF(13367, 2);
	// void() ad_dcrossbow_fire2 =[ $tfire2, ad_dcrossbow_fire3 ] {ad_ai_face();};
	QCPP_STATE(175.0f, G->ad_dcrossbow_fire3);
	QCPP_CALL(552362, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:343
void ad_dcrossbow_fire3 ()
{
	QCPP_ENTERF(13368, 2);
	// void() ad_dcrossbow_fire3 =[ $tfire3, ad_dcrossbow_fire5 ] {ad_ai_face();};
	QCPP_STATE(176.0f, G->ad_dcrossbow_fire5);
	QCPP_CALL(552365, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:344
void ad_dcrossbow_fire5 ()
{
	QCPP_ENTERF(13369, 2);
	// void() ad_dcrossbow_fire5 =[ $tfire5, ad_dcrossbow_fire7 ] {};
	QCPP_STATE(177.0f, G->ad_dcrossbow_fire7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:345
void ad_dcrossbow_fire7 ()
{
	QCPP_ENTERF(13370, 2);
	// void() ad_dcrossbow_fire7 =[ $tfire7, ad_dcrossbow_fire9 ] {};
	QCPP_STATE(178.0f, G->ad_dcrossbow_fire9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:346
void ad_dcrossbow_fire9 ()
{
	QCPP_ENTERF(13371, 2);
	// void() ad_dcrossbow_fire9 =[ $tfire9, ad_dcrossbow_fire11] {};
	QCPP_STATE(179.0f, G->ad_dcrossbow_fire11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:347
void ad_dcrossbow_fire11 ()
{
	QCPP_ENTERF(13372, 2);
	// void() ad_dcrossbow_fire11 =[ $tfire11, ad_dcrossbow_fire12] {};
	QCPP_STATE(180.0f, G->ad_dcrossbow_fire12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:348
void ad_dcrossbow_fire12 ()
{
	QCPP_ENTERF(13373, 2);
	// void() ad_dcrossbow_fire12 =[ $tfire12, ad_dcrossbow_fire13] {};
	QCPP_STATE(181.0f, G->ad_dcrossbow_fire13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:349
void ad_dcrossbow_fire13 ()
{
	QCPP_ENTERF(13374, 2);
	// void() ad_dcrossbow_fire13 =[ $tfire13, ad_dcrossbow_fire14] {};
	QCPP_STATE(182.0f, G->ad_dcrossbow_fire14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:350
void ad_dcrossbow_fire14 ()
{
	QCPP_ENTERF(13375, 2);
	// void() ad_dcrossbow_fire14 =[ $tfire14, ad_dcrossbow_fire15] {};
	QCPP_STATE(183.0f, G->ad_dcrossbow_fire15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:351
void ad_dcrossbow_fire15 ()
{
	QCPP_ENTERF(13376, 7);
	// void() ad_dcrossbow_fire15 =[ $tfire15, ad_dcrossbow_fire16] {
	QCPP_STATE(184.0f, G->ad_dcrossbow_fire16);
	// sound (self, ad_CHAN_WEAPON, self.ad_sight_sound, 1, ad_ATTN_NORM);};
	F(OFS_PARM2) = QF(E(G->self)->ad_sight_sound);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(552387, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:353
void ad_dcrossbow_fire16 ()
{
	QCPP_ENTERF(13377, 2);
	// void() ad_dcrossbow_fire16 =[ $tfire16, ad_dcrossbow_fire18] {};
	QCPP_STATE(185.0f, G->ad_dcrossbow_fire18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:354
void ad_dcrossbow_fire18 ()
{
	QCPP_ENTERF(13378, 2);
	// void() ad_dcrossbow_fire18 =[ $tfire18, ad_dcrossbow_fire20] {};
	QCPP_STATE(186.0f, G->ad_dcrossbow_fire20);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:355
void ad_dcrossbow_fire20 ()
{
	QCPP_ENTERF(13379, 2);
	// void() ad_dcrossbow_fire20 =[ $tfire20, ad_dcrossbow_fire22] {};
	QCPP_STATE(187.0f, G->ad_dcrossbow_fire22);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:356
void ad_dcrossbow_fire22 ()
{
	QCPP_ENTERF(13380, 2);
	// void() ad_dcrossbow_fire22 =[ $tfire22, ad_dcrossbow_fire24] {};
	QCPP_STATE(188.0f, G->ad_dcrossbow_fire24);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:357
void ad_dcrossbow_fire24 ()
{
	QCPP_ENTERF(13381, 2);
	// void() ad_dcrossbow_fire24 =[ $tfire24, ad_dcrossbow_fire26] {};
	QCPP_STATE(189.0f, G->ad_dcrossbow_fire26);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:358
void ad_dcrossbow_fire26 ()
{
	QCPP_ENTERF(13382, 2);
	// void() ad_dcrossbow_fire26 =[ $tfire26, ad_dcrossbow_fire28] {ad_ai_face();};
	QCPP_STATE(190.0f, G->ad_dcrossbow_fire28);
	QCPP_CALL(552400, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:359
void ad_dcrossbow_fire28 ()
{
	QCPP_ENTERF(13383, 2);
	// void() ad_dcrossbow_fire28 =[ $tfire28, ad_dcrossbow_fire30] {ad_ai_face();};
	QCPP_STATE(191.0f, G->ad_dcrossbow_fire30);
	QCPP_CALL(552403, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:360
void ad_dcrossbow_fire30 ()
{
	QCPP_ENTERF(13384, 2);
	// void() ad_dcrossbow_fire30 =[ $tfire30, ad_dcrossbow_hold1] {ad_ai_face();
	QCPP_STATE(192.0f, G->ad_dcrossbow_hold1);
	qc::ad_ai_face();
	// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT;   // Don't exit straight away
	QSETF(G->self, fld::ad_weaponswitch, 552408, G->time + G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:366
void ad_dcrossbow_checkattack ()
{
	QCPP_ENTERF(13385, 3);
	float ad_boltspeed, t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.health < 1) ad_dcrossbow_stop1();
	if (E(E(G->self)->enemy)->health < 1.0f)
	{
		qc::ad_dcrossbow_stop1();
		// };
		QCPP_LEAVE(); return;
	}
	// if (ad_visible(self.enemy)) {
	t0 = qc::ad_visible(QI(QF(E(G->self)->enemy))) != 0.0f;
	if (QI(t0))
	{
		// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT;
		QSETF(G->self, fld::ad_weaponswitch, 552426, G->time + G->TRUE_);
		// if (!ad_visblocked_wide(self.enemy, self.ad_attack_offset, '0 0 0')) {
		t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, 0.0f));
		if (QI(t0)) goto s552472;
		// if (ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) self.ad_th_melee();
		t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand) != 0.0f;
		if (QI(t0))
		{
			QCALLD(E(G->self)->ad_th_melee);
			// else {
			goto s552472;
		}
		// ad_boltspeed = VR_ADKnightBoltSpeed();
		ad_boltspeed = qc::VR_ADKnightBoltSpeed();
		// self.ad_attack_track = ad_SUB_Tracking(self.ad_attack_track, self.ad_attack_offset, self.enemy, ad_boltspeed);
		QSETV(OFS_RETURN, qc::ad_SUB_Tracking(E(G->self)->ad_attack_track, E(G->self)->ad_attack_offset, QI(QF(E(G->self)->enemy)), ad_boltspeed));
		QSETV3(G->self, fld::ad_attack_track, 552449, QV(OFS_RETURN));
		// self.ad_attack_chance = self.ad_attack_chance + 0.2;
		QSETF(G->self, fld::ad_attack_chance, 552453, E(G->self)->ad_attack_chance + 0.200000003f);
		// if (random() < self.ad_attack_chance) ad_dcrossbow_fire1();
		F(OFS_RETURN) = qbi::random();
		if (!(F(OFS_RETURN) < E(G->self)->ad_attack_chance)) goto s552472;
		qc::ad_dcrossbow_fire1();
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_weaponswitch < time+0.1) ad_dcrossbow_stop1();
	if (E(G->self)->ad_weaponswitch < (G->time + 0.100000001f))
	{
		qc::ad_dcrossbow_stop1();
		// };
		QCPP_LEAVE(); return;
	}
	// if (self.ad_attack_state == ad_AS_MISSILE) self.think = ad_dcrossbow_slide1;
	if (E(G->self)->ad_attack_state == G->QVR_HS_RIGHT_SHOULDER_HOLSTER_)
	{
		QSETI(G->self, fld::think, 552470, G->ad_dcrossbow_slide1);
	}
	// };
s552472:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:406
void ad_dcrossbow_slide1 ()
{
	QCPP_ENTERF(13386, 3);
	glm::vec3 v0;
	// void() ad_dcrossbow_slide1 =[ $tslide1, ad_dcrossbow_slide2 ] {ad_ai_run_slide(4);
	QCPP_STATE(201.0f, G->ad_dcrossbow_slide2);
	qc::ad_ai_run_slide(4.0f);
	// self.ad_attack_state = ad_AS_SLIDING;   // Update type of attack
	QSETF(G->self, fld::ad_attack_state, 552476, G->VR_ATT_DAGGER_);
	// self.ad_attack_chance = 0.5;    // higher chance to attack because moving
	QSETF(G->self, fld::ad_attack_chance, 552478, 0.5f);
	// self.ad_attack_track = self.enemy.origin; // reset enemy origin ready for tracking
	v0 = E(E(G->self)->enemy)->origin;
	QSETV3(G->self, fld::ad_attack_track, 552482, v0);
	// ad_dcrossbow_checkattack();    // Start tracking the player
	qc::ad_dcrossbow_checkattack();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:412
void ad_dcrossbow_slide2 ()
{
	QCPP_ENTERF(13387, 3);
	// void() ad_dcrossbow_slide2 =[ $tslide2, ad_dcrossbow_slide3 ] {ad_ai_run_slide(6);ad_dcrossbow_checkattack();};
	QCPP_STATE(202.0f, G->ad_dcrossbow_slide3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(552488, 1, qct::ad_ai_run_slide);
	QCPP_CALL(552489, 0, qct::ad_dcrossbow_checkattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:413
void ad_dcrossbow_slide3 ()
{
	QCPP_ENTERF(13388, 3);
	// void() ad_dcrossbow_slide3 =[ $tslide3, ad_dcrossbow_slide4 ] {ad_ai_run_slide(4);ad_dcrossbow_checkattack();};
	QCPP_STATE(203.0f, G->ad_dcrossbow_slide4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(552493, 1, qct::ad_ai_run_slide);
	QCPP_CALL(552494, 0, qct::ad_dcrossbow_checkattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:414
void ad_dcrossbow_slide4 ()
{
	QCPP_ENTERF(13389, 3);
	// void() ad_dcrossbow_slide4 =[ $tslide4, ad_dcrossbow_slide5 ] {ad_ai_run_slide(2);ad_dcrossbow_checkattack();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(204.0f, G->ad_dcrossbow_slide5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(552498, 1, qct::ad_ai_run_slide);
	QCPP_CALL(552499, 0, qct::ad_dcrossbow_checkattack);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(552501, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:415
void ad_dcrossbow_slide5 ()
{
	QCPP_ENTERF(13390, 3);
	// void() ad_dcrossbow_slide5 =[ $tslide5, ad_dcrossbow_slide6 ] {ad_ai_run_slide(4);ad_dcrossbow_checkattack();};
	QCPP_STATE(205.0f, G->ad_dcrossbow_slide6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(552505, 1, qct::ad_ai_run_slide);
	QCPP_CALL(552506, 0, qct::ad_dcrossbow_checkattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:416
void ad_dcrossbow_slide6 ()
{
	QCPP_ENTERF(13391, 3);
	// void() ad_dcrossbow_slide6 =[ $tslide6, ad_dcrossbow_slide7 ] {ad_ai_run_slide(6);ad_dcrossbow_checkattack();};
	QCPP_STATE(206.0f, G->ad_dcrossbow_slide7);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(552510, 1, qct::ad_ai_run_slide);
	QCPP_CALL(552511, 0, qct::ad_dcrossbow_checkattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:417
void ad_dcrossbow_slide7 ()
{
	QCPP_ENTERF(13392, 3);
	// void() ad_dcrossbow_slide7 =[ $tslide7, ad_dcrossbow_slide8 ] {ad_ai_run_slide(4);ad_dcrossbow_checkattack();};
	QCPP_STATE(207.0f, G->ad_dcrossbow_slide8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(552515, 1, qct::ad_ai_run_slide);
	QCPP_CALL(552516, 0, qct::ad_dcrossbow_checkattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:418
void ad_dcrossbow_slide8 ()
{
	QCPP_ENTERF(13393, 3);
	float t0;
	// void() ad_dcrossbow_slide8 =[ $tslide8, ad_dcrossbow_slide1 ] {ad_ai_run_slide(2);
	QCPP_STATE(208.0f, G->ad_dcrossbow_slide1);
	qc::ad_ai_run_slide(2.0f);
	// if (!ad_visblocked_wide(self.enemy, '0 0 28', '0 0 0')) self.think = ad_dcrossbow_hold1;
	t0 = qc::ad_visblocked_wide(QI(QF(E(G->self)->enemy)), glm::vec3(0.0f, 0.0f, 28.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	if (!QI(t0))
	{
		QSETI(G->self, fld::think, 552527, G->ad_dcrossbow_hold1);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_dcrossbow_checkattack();
	qc::ad_dcrossbow_checkattack();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:425
void ad_dcrossbow_slideup1 ()
{
	QCPP_ENTERF(13394, 2);
	// void() ad_dcrossbow_slideup1 =[ $tready1, ad_dcrossbow_slideup2 ] {ad_ai_face();
	QCPP_STATE(161.0f, G->ad_dcrossbow_slideup2);
	qc::ad_ai_face();
	// self.ad_weaponstate = ad_CROSS_DOWN;  // Crossbow animation state
	QSETF(G->self, fld::ad_weaponstate, 552534, G->TRUE_);
	// self.lefty = rint(random());  // Randomize strafe direction
	F(OFS_RETURN) = qbi::rint(qbi::random());
	QSETF(G->self, fld::lefty, 552539, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:429
void ad_dcrossbow_slideup2 ()
{
	QCPP_ENTERF(13395, 2);
	// void() ad_dcrossbow_slideup2 =[ $tready2, ad_dcrossbow_slideup3 ] {};
	QCPP_STATE(162.0f, G->ad_dcrossbow_slideup3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:430
void ad_dcrossbow_slideup3 ()
{
	QCPP_ENTERF(13396, 2);
	// void() ad_dcrossbow_slideup3 =[ $tready3, ad_dcrossbow_slideup4 ] {ad_ai_face();};
	QCPP_STATE(163.0f, G->ad_dcrossbow_slideup4);
	QCPP_CALL(552545, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:431
void ad_dcrossbow_slideup4 ()
{
	QCPP_ENTERF(13397, 2);
	// void() ad_dcrossbow_slideup4 =[ $tready4, ad_dcrossbow_slideup5 ] {};
	QCPP_STATE(164.0f, G->ad_dcrossbow_slideup5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:432
void ad_dcrossbow_slideup5 ()
{
	QCPP_ENTERF(13398, 2);
	// void() ad_dcrossbow_slideup5 =[ $tready5, ad_dcrossbow_slideup6 ] {ad_ai_face();};
	QCPP_STATE(165.0f, G->ad_dcrossbow_slideup6);
	QCPP_CALL(552550, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:433
void ad_dcrossbow_slideup6 ()
{
	QCPP_ENTERF(13399, 3);
	// void() ad_dcrossbow_slideup6 =[ $tready6, ad_dcrossbow_slideup7 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(166.0f, G->ad_dcrossbow_slideup7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(552554, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:434
void ad_dcrossbow_slideup7 ()
{
	QCPP_ENTERF(13400, 2);
	// void() ad_dcrossbow_slideup7 =[ $tready7, ad_dcrossbow_slide1 ] {ad_ai_face();
	QCPP_STATE(167.0f, G->ad_dcrossbow_slide1);
	qc::ad_ai_face();
	// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT;   // Don't exit straight away
	QSETF(G->self, fld::ad_weaponswitch, 552559, G->time + G->TRUE_);
	// self.ad_weaponstate = ad_CROSS_UP;  // Crossbow animation in correct state for slide/hold
	QSETF(G->self, fld::ad_weaponstate, 552561, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:441
void ad_dcrossbow_checkslide ()
{
	QCPP_ENTERF(13401, 3);
	// if (self.ad_weaponstate == ad_CROSS_DOWN) ad_dcrossbow_slideup1();
	if (E(G->self)->ad_weaponstate == G->TRUE_)
	{
		qc::ad_dcrossbow_slideup1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_dcrossbow_slide1();
	qc::ad_dcrossbow_slide1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:449
void ad_dcrossbow_hold1 ()
{
	QCPP_ENTERF(13402, 2);
	glm::vec3 v0;
	// void() ad_dcrossbow_hold1 =[ $thold1, ad_dcrossbow_hold2 ] {ad_ai_face();
	QCPP_STATE(168.0f, G->ad_dcrossbow_hold2);
	qc::ad_ai_face();
	// self.ad_attack_state = ad_AS_MISSILE;   // Update type of attack
	QSETF(G->self, fld::ad_attack_state, 552573, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// if (self.ad_attack_chance < 0) self.ad_attack_chance = 0.5;
	if (E(G->self)->ad_attack_chance < 0.0f)
	{
		QSETF(G->self, fld::ad_attack_chance, 552578, 0.5f);
		// else self.ad_attack_chance = 0;   // Initial chance of attack is low
	}
	else
	{
		QSETF(G->self, fld::ad_attack_chance, 552581, 0.0f);
		// self.ad_attack_track = self.enemy.origin; // reset enemy origin ready for tracking
	}
	v0 = E(E(G->self)->enemy)->origin;
	QSETV3(G->self, fld::ad_attack_track, 552585, v0);
	// ad_dcrossbow_checkattack();
	qc::ad_dcrossbow_checkattack();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:457
void ad_dcrossbow_hold2 ()
{
	QCPP_ENTERF(13403, 2);
	// void() ad_dcrossbow_hold2 =[ $thold2, ad_dcrossbow_hold3 ] {ad_dcrossbow_checkattack();};
	QCPP_STATE(169.0f, G->ad_dcrossbow_hold3);
	QCPP_CALL(552590, 0, qct::ad_dcrossbow_checkattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:458
void ad_dcrossbow_hold3 ()
{
	QCPP_ENTERF(13404, 2);
	// void() ad_dcrossbow_hold3 =[ $thold3, ad_dcrossbow_hold4 ] {ad_ai_face();ad_dcrossbow_checkattack();};
	QCPP_STATE(170.0f, G->ad_dcrossbow_hold4);
	QCPP_CALL(552593, 0, qct::ad_ai_face);
	QCPP_CALL(552594, 0, qct::ad_dcrossbow_checkattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:459
void ad_dcrossbow_hold4 ()
{
	QCPP_ENTERF(13405, 2);
	// void() ad_dcrossbow_hold4 =[ $thold4, ad_dcrossbow_hold5 ] {ad_dcrossbow_checkattack();};
	QCPP_STATE(171.0f, G->ad_dcrossbow_hold5);
	QCPP_CALL(552597, 0, qct::ad_dcrossbow_checkattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:460
void ad_dcrossbow_hold5 ()
{
	QCPP_ENTERF(13406, 2);
	// void() ad_dcrossbow_hold5 =[ $thold5, ad_dcrossbow_hold6 ] {ad_ai_face();ad_dcrossbow_checkattack();};
	QCPP_STATE(172.0f, G->ad_dcrossbow_hold6);
	QCPP_CALL(552600, 0, qct::ad_ai_face);
	QCPP_CALL(552601, 0, qct::ad_dcrossbow_checkattack);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:461
void ad_dcrossbow_hold6 ()
{
	QCPP_ENTERF(13407, 2);
	float t0;
	// void() ad_dcrossbow_hold6 =[ $thold6, ad_dcrossbow_hold1 ] {
	QCPP_STATE(173.0f, G->ad_dcrossbow_hold1);
	// if (random() < 0.5) self.think = ad_dcrossbow_slide1;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::think, 552607, G->ad_dcrossbow_slide1);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_dcrossbow_checkattack();
	qc::ad_dcrossbow_checkattack();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:468
void ad_dcrossbow_ready1 ()
{
	QCPP_ENTERF(13408, 2);
	// void() ad_dcrossbow_ready1 =[ $tready1, ad_dcrossbow_ready2 ] {ad_ai_face();
	QCPP_STATE(161.0f, G->ad_dcrossbow_ready2);
	qc::ad_ai_face();
	// self.ad_weaponstate = ad_CROSS_DOWN;  // Crossbow animation state
	QSETF(G->self, fld::ad_weaponstate, 552614, G->TRUE_);
	// self.lefty = rint(random());  // Randomize strafe direction
	F(OFS_RETURN) = qbi::rint(qbi::random());
	QSETF(G->self, fld::lefty, 552619, F(OFS_RETURN));
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:472
void ad_dcrossbow_ready2 ()
{
	QCPP_ENTERF(13409, 2);
	// void() ad_dcrossbow_ready2 =[ $tready2, ad_dcrossbow_ready3 ] {};
	QCPP_STATE(162.0f, G->ad_dcrossbow_ready3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:473
void ad_dcrossbow_ready3 ()
{
	QCPP_ENTERF(13410, 2);
	// void() ad_dcrossbow_ready3 =[ $tready3, ad_dcrossbow_ready4 ] {ad_ai_face();};
	QCPP_STATE(163.0f, G->ad_dcrossbow_ready4);
	QCPP_CALL(552625, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:474
void ad_dcrossbow_ready4 ()
{
	QCPP_ENTERF(13411, 2);
	// void() ad_dcrossbow_ready4 =[ $tready4, ad_dcrossbow_ready5 ] {};
	QCPP_STATE(164.0f, G->ad_dcrossbow_ready5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:475
void ad_dcrossbow_ready5 ()
{
	QCPP_ENTERF(13412, 2);
	// void() ad_dcrossbow_ready5 =[ $tready5, ad_dcrossbow_ready6 ] {ad_ai_face();};
	QCPP_STATE(165.0f, G->ad_dcrossbow_ready6);
	QCPP_CALL(552630, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:476
void ad_dcrossbow_ready6 ()
{
	QCPP_ENTERF(13413, 3);
	// void() ad_dcrossbow_ready6 =[ $tready6, ad_dcrossbow_ready7 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(166.0f, G->ad_dcrossbow_ready7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(552634, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:477
void ad_dcrossbow_ready7 ()
{
	QCPP_ENTERF(13414, 2);
	// void() ad_dcrossbow_ready7 =[ $tready7, ad_dcrossbow_hold1 ] {ad_ai_face();
	QCPP_STATE(167.0f, G->ad_dcrossbow_hold1);
	qc::ad_ai_face();
	// self.ad_weaponswitch = time + ad_CROSS_TIMEOUT; // Don't exit straight away
	QSETF(G->self, fld::ad_weaponswitch, 552639, G->time + G->TRUE_);
	// self.ad_weaponstate = ad_CROSS_UP;    // Crossbow animation in correct state for slide/hold
	QSETF(G->self, fld::ad_weaponstate, 552641, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:487
void ad_dcrossbow_slice1 ()
{
	QCPP_ENTERF(13415, 4);
	// void() ad_dcrossbow_slice1 =[ $slice2, ad_dcrossbow_slice2 ] {self.ad_weaponstate = ad_CROSS_DOWN;ad_ai_face();};
	QCPP_STATE(135.0f, G->ad_dcrossbow_slice2);
	QSETF(G->self, fld::ad_weaponstate, 552645, G->TRUE_);
	qc::ad_ai_face();
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:488
void ad_dcrossbow_slice2 ()
{
	QCPP_ENTERF(13416, 2);
	// void() ad_dcrossbow_slice2 =[ $slice3, ad_dcrossbow_slice3 ] {ad_ai_face(); ad_dcrossbow_crossbow_sound();};
	QCPP_STATE(136.0f, G->ad_dcrossbow_slice3);
	QCPP_CALL(552650, 0, qct::ad_ai_face);
	QCPP_CALL(552651, 0, qct::ad_dcrossbow_crossbow_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:489
void ad_dcrossbow_slice3 ()
{
	QCPP_ENTERF(13417, 2);
	// void() ad_dcrossbow_slice3 =[ $slice4, ad_dcrossbow_slice4 ] {ad_ai_face();};
	QCPP_STATE(137.0f, G->ad_dcrossbow_slice4);
	QCPP_CALL(552654, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:490
void ad_dcrossbow_slice4 ()
{
	QCPP_ENTERF(13418, 2);
	// void() ad_dcrossbow_slice4 =[ $slice5, ad_dcrossbow_slice5 ] {ad_ai_melee();};
	QCPP_STATE(138.0f, G->ad_dcrossbow_slice5);
	QCPP_CALL(552657, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:491
void ad_dcrossbow_slice5 ()
{
	QCPP_ENTERF(13419, 5);
	// void() ad_dcrossbow_slice5 =[ $slice6, ad_dcrossbow_slice6 ] {self.ad_meleecontact=ad_TRUE;ad_ai_meleesmash(15);};
	QCPP_STATE(139.0f, G->ad_dcrossbow_slice6);
	QSETF(G->self, fld::ad_meleecontact, 552660, G->TRUE_);
	qc::ad_ai_meleesmash(15.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:492
void ad_dcrossbow_slice6 ()
{
	QCPP_ENTERF(13420, 2);
	// void() ad_dcrossbow_slice6 =[ $slice7, ad_dcrossbow_slice7 ] {ad_ai_melee();self.ad_meleecontact=ad_FALSE;};
	QCPP_STATE(140.0f, G->ad_dcrossbow_slice7);
	qc::ad_ai_melee();
	QSETF(G->self, fld::ad_meleecontact, 552667, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:493
void ad_dcrossbow_slice7 ()
{
	QCPP_ENTERF(13421, 2);
	// void() ad_dcrossbow_slice7 =[ $slice8, ad_dcrossbow_slice8 ] {};
	QCPP_STATE(141.0f, G->ad_dcrossbow_slice8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:494
void ad_dcrossbow_slice8 ()
{
	QCPP_ENTERF(13422, 2);
	// void() ad_dcrossbow_slice8 =[ $slice9, ad_dcrossbow_slice9 ] {};
	QCPP_STATE(142.0f, G->ad_dcrossbow_slice9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:495
void ad_dcrossbow_slice9 ()
{
	QCPP_ENTERF(13423, 2);
	// void() ad_dcrossbow_slice9 =[ $slice10, ad_dcrossbow_slice10 ] {};
	QCPP_STATE(143.0f, G->ad_dcrossbow_slice10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:496
void ad_dcrossbow_slice10 ()
{
	QCPP_ENTERF(13424, 2);
	// void() ad_dcrossbow_slice10 =[ $slice11, ad_dcrossbow_slice11 ] {ad_ai_face();};
	QCPP_STATE(144.0f, G->ad_dcrossbow_slice11);
	QCPP_CALL(552677, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:497
void ad_dcrossbow_slice11 ()
{
	QCPP_ENTERF(13425, 2);
	// void() ad_dcrossbow_slice11 =[ $slice12, ad_dcrossbow_slice1 ] {ad_dcrossbow_checkmelee();};
	QCPP_STATE(145.0f, G->ad_dcrossbow_slice1);
	QCPP_CALL(552680, 0, qct::ad_dcrossbow_checkmelee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:501
void ad_dcrossbow_smash1 ()
{
	QCPP_ENTERF(13426, 5);
	// void() ad_dcrossbow_smash1 =[ $smash2, ad_dcrossbow_smash2 ] {self.ad_weaponstate = ad_CROSS_DOWN;ad_ai_charge(1);};
	QCPP_STATE(147.0f, G->ad_dcrossbow_smash2);
	QSETF(G->self, fld::ad_weaponstate, 552683, G->TRUE_);
	qc::ad_ai_charge(1.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:502
void ad_dcrossbow_smash2 ()
{
	QCPP_ENTERF(13427, 3);
	// void() ad_dcrossbow_smash2 =[ $smash3, ad_dcrossbow_smash3 ] {ad_ai_charge(7);};
	QCPP_STATE(148.0f, G->ad_dcrossbow_smash3);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(552690, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:503
void ad_dcrossbow_smash3 ()
{
	QCPP_ENTERF(13428, 3);
	// void() ad_dcrossbow_smash3 =[ $smash4, ad_dcrossbow_smash4 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(4);};
	QCPP_STATE(149.0f, G->ad_dcrossbow_smash4);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(552694, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(552696, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:504
void ad_dcrossbow_smash4 ()
{
	QCPP_ENTERF(13429, 2);
	// void() ad_dcrossbow_smash4 =[ $smash5, ad_dcrossbow_smash5 ] {ad_ai_face();};
	QCPP_STATE(150.0f, G->ad_dcrossbow_smash5);
	QCPP_CALL(552699, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:505
void ad_dcrossbow_smash5 ()
{
	QCPP_ENTERF(13430, 2);
	// void() ad_dcrossbow_smash5 =[ $smash6, ad_dcrossbow_smash6 ] {ad_dcrossbow_crossbow_sound(); ad_ai_charge(3);};
	QCPP_STATE(151.0f, G->ad_dcrossbow_smash6);
	QCPP_CALL(552702, 0, qct::ad_dcrossbow_crossbow_sound);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(552704, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:506
void ad_dcrossbow_smash6 ()
{
	QCPP_ENTERF(13431, 3);
	// void() ad_dcrossbow_smash6 =[ $smash7, ad_dcrossbow_smash7 ] {ad_ai_charge(4);ad_ai_melee();};
	QCPP_STATE(152.0f, G->ad_dcrossbow_smash7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(552708, 1, qct::ad_ai_charge);
	QCPP_CALL(552709, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:507
void ad_dcrossbow_smash7 ()
{
	QCPP_ENTERF(13432, 3);
	// void() ad_dcrossbow_smash7 =[ $smash8, ad_dcrossbow_smash8 ] {ad_monster_footstep(ad_FALSE);self.ad_meleecontact=ad_TRUE;ad_ai_meleesmash(15);};
	QCPP_STATE(153.0f, G->ad_dcrossbow_smash8);
	qc::ad_monster_footstep(G->cVR_OffHand);
	QSETF(G->self, fld::ad_meleecontact, 552714, G->TRUE_);
	qc::ad_ai_meleesmash(15.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:508
void ad_dcrossbow_smash8 ()
{
	QCPP_ENTERF(13433, 3);
	// void() ad_dcrossbow_smash8 =[ $smash9, ad_dcrossbow_smash9 ] {ad_ai_charge(3);ad_ai_melee();self.ad_meleecontact=ad_FALSE;};
	QCPP_STATE(154.0f, G->ad_dcrossbow_smash9);
	qc::ad_ai_charge(3.0f);
	qc::ad_ai_melee();
	QSETF(G->self, fld::ad_meleecontact, 552723, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:509
void ad_dcrossbow_smash9 ()
{
	QCPP_ENTERF(13434, 3);
	// void() ad_dcrossbow_smash9 =[ $smash10, ad_dcrossbow_smash10 ] {ad_ai_charge(1);};
	QCPP_STATE(155.0f, G->ad_dcrossbow_smash10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(552728, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:510
void ad_dcrossbow_smash10 ()
{
	QCPP_ENTERF(13435, 3);
	// void() ad_dcrossbow_smash10 =[ $smash12, ad_dcrossbow_smash11 ] {ad_ai_charge(1);};
	QCPP_STATE(157.0f, G->ad_dcrossbow_smash11);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(552732, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:511
void ad_dcrossbow_smash11 ()
{
	QCPP_ENTERF(13436, 2);
	// void() ad_dcrossbow_smash11 =[ $smash13, ad_dcrossbow_smash1 ] {ad_dcrossbow_checkmelee();};
	QCPP_STATE(158.0f, G->ad_dcrossbow_smash1);
	QCPP_CALL(552735, 0, qct::ad_dcrossbow_checkmelee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:515
void ad_dcrossbow_melee ()
{
	QCPP_ENTERF(13437, 7);
	// self.ad_meleeattack = self.ad_meleeattack + 1;
	QSETF(G->self, fld::ad_meleeattack, 552739, E(G->self)->ad_meleeattack + 1.0f);
	// if (self.ad_meleeattack == 1) ad_dcrossbow_slice1();
	if (E(G->self)->ad_meleeattack == 1.0f)
	{
		qc::ad_dcrossbow_slice1();
		// };
		QCPP_LEAVE(); return;
	}
	// else { ad_dcrossbow_smash1(); self.ad_meleeattack = 0; }
	qc::ad_dcrossbow_smash1();
	QSETF(G->self, fld::ad_meleeattack, 552747, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:524
void ad_dcrossbow_checkmelee ()
{
	QCPP_ENTERF(13438, 3);
	float t0;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.enemy.health < 1) ad_ai_run(0);
	if (E(E(G->self)->enemy)->health < 1.0f)
	{
		qc::ad_ai_run(0.0f);
		// };
		QCPP_LEAVE(); return;
	}
	// if (!ad_ai_checkmelee(ad_MONAI_MELEEKNIGHT,ad_FALSE)) {
	t0 = qc::ad_ai_checkmelee(G->VR_TD_FROM_, G->cVR_OffHand);
	if (!QI(t0))
	{
		// self.ad_attack_chance = -1; // Start with higher percentage
		QSETF(G->self, fld::ad_attack_chance, 552766, -1.0f);
		// ad_dcrossbow_ready1();   // Raise up crossbow ready
		qc::ad_dcrossbow_ready1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_dcrossbow_melee();
	qc::ad_dcrossbow_melee();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:542
void ad_dcrossbow_painA1 ()
{
	QCPP_ENTERF(13439, 4);
	// void() ad_dcrossbow_painA1 =[ $painA1,  ad_dcrossbow_painA2 ] {self.ad_weaponstate = ad_CROSS_DOWN;};
	QCPP_STATE(209.0f, G->ad_dcrossbow_painA2);
	QSETF(G->self, fld::ad_weaponstate, 552773, G->TRUE_);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:543
void ad_dcrossbow_painA2 ()
{
	QCPP_ENTERF(13440, 2);
	// void() ad_dcrossbow_painA2 =[ $painA2,  ad_dcrossbow_painA3 ] {};
	QCPP_STATE(210.0f, G->ad_dcrossbow_painA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:544
void ad_dcrossbow_painA3 ()
{
	QCPP_ENTERF(13441, 2);
	// void() ad_dcrossbow_painA3 =[ $painA3,  ad_dcrossbow_painA4 ] {};
	QCPP_STATE(211.0f, G->ad_dcrossbow_painA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:545
void ad_dcrossbow_painA4 ()
{
	QCPP_ENTERF(13442, 2);
	// void() ad_dcrossbow_painA4 =[ $painA4,  ad_dcrossbow_painA5 ] {};
	QCPP_STATE(212.0f, G->ad_dcrossbow_painA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:546
void ad_dcrossbow_painA5 ()
{
	QCPP_ENTERF(13443, 2);
	// void() ad_dcrossbow_painA5 =[ $painA5,  ad_dcrossbow_run1 ] {};
	QCPP_STATE(213.0f, G->ad_dcrossbow_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:548
void ad_dcrossbow_painD1 ()
{
	QCPP_ENTERF(13444, 4);
	// void() ad_dcrossbow_painD1 =[ $painD1,  ad_dcrossbow_painD2 ] {self.ad_weaponstate = ad_CROSS_DOWN;};
	QCPP_STATE(214.0f, G->ad_dcrossbow_painD2);
	QSETF(G->self, fld::ad_weaponstate, 552785, G->TRUE_);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:549
void ad_dcrossbow_painD2 ()
{
	QCPP_ENTERF(13445, 2);
	// void() ad_dcrossbow_painD2 =[ $painD2,  ad_dcrossbow_painD3 ] {};
	QCPP_STATE(215.0f, G->ad_dcrossbow_painD3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:550
void ad_dcrossbow_painD3 ()
{
	QCPP_ENTERF(13446, 2);
	// void() ad_dcrossbow_painD3 =[ $painD3,  ad_dcrossbow_painD4 ] {};
	QCPP_STATE(216.0f, G->ad_dcrossbow_painD4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:551
void ad_dcrossbow_painD4 ()
{
	QCPP_ENTERF(13447, 3);
	// void() ad_dcrossbow_painD4 =[ $painD4,  ad_dcrossbow_painD5 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(217.0f, G->ad_dcrossbow_painD5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(552794, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:552
void ad_dcrossbow_painD5 ()
{
	QCPP_ENTERF(13448, 2);
	// void() ad_dcrossbow_painD5 =[ $painD5,  ad_dcrossbow_painD6 ] {};
	QCPP_STATE(218.0f, G->ad_dcrossbow_painD6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:553
void ad_dcrossbow_painD6 ()
{
	QCPP_ENTERF(13449, 2);
	// void() ad_dcrossbow_painD6 =[ $painD6,  ad_dcrossbow_painD7 ] {};
	QCPP_STATE(219.0f, G->ad_dcrossbow_painD7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:554
void ad_dcrossbow_painD7 ()
{
	QCPP_ENTERF(13450, 2);
	// void() ad_dcrossbow_painD7 =[ $painD7,  ad_dcrossbow_painD8 ] {};
	QCPP_STATE(220.0f, G->ad_dcrossbow_painD8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:555
void ad_dcrossbow_painD8 ()
{
	QCPP_ENTERF(13451, 3);
	// void() ad_dcrossbow_painD8 =[ $painD8,  ad_dcrossbow_painD9 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(221.0f, G->ad_dcrossbow_painD9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(552804, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:556
void ad_dcrossbow_painD9 ()
{
	QCPP_ENTERF(13452, 2);
	// void() ad_dcrossbow_painD9 =[ $painD9,  ad_dcrossbow_painD10 ] {};
	QCPP_STATE(222.0f, G->ad_dcrossbow_painD10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:557
void ad_dcrossbow_painD10 ()
{
	QCPP_ENTERF(13453, 2);
	// void() ad_dcrossbow_painD10=[ $painD10,  ad_dcrossbow_painD11 ] {};
	QCPP_STATE(223.0f, G->ad_dcrossbow_painD11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:558
void ad_dcrossbow_painD11 ()
{
	QCPP_ENTERF(13454, 2);
	// void() ad_dcrossbow_painD11=[ $painD11,  ad_dcrossbow_run1 ] {};
	QCPP_STATE(224.0f, G->ad_dcrossbow_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:561
void ad_dcrossbow_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(13455, 3);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// if (self.ad_pain_check == 1) {
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			// if (random() < 0.85) ad_dcrossbow_painA1 (); // classic, body recoil
			t0 = qbi::random() < 0.850000024f;
			if (QI(t0))
			{
				qc::ad_dcrossbow_painA1();
				// else {
				goto s552846;
			}
			// ad_dcrossbow_painD1 ();   // Cool stumble, hand over mouth
			qc::ad_dcrossbow_painD1();
			// self.ad_pain_finished = time + 2; // long animation
			QSETF(G->self, fld::ad_pain_finished, 552834, G->time + 2.0f);
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 1.1;
			QSETF(G->self, fld::ad_pain_finished, 552841, G->time + 1.10000002f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 552843, 0.0f);
			// ad_dcrossbow_painD1 ();
			qc::ad_dcrossbow_painD1();
		}
		// };
	}
s552846:
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:586
void ad_dcrossbow_die1 ()
{
	QCPP_ENTERF(13456, 3);
	// void() ad_dcrossbow_die1 =[ $death1, ad_dcrossbow_die2 ] {ad_ai_forward(10);};
	QCPP_STATE(225.0f, G->ad_dcrossbow_die2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(552849, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:587
void ad_dcrossbow_die2 ()
{
	QCPP_ENTERF(13457, 2);
	// void() ad_dcrossbow_die2 =[ $death2, ad_dcrossbow_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	QCPP_STATE(226.0f, G->ad_dcrossbow_die3);
	QCPP_CALL(552852, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(552854, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:588
void ad_dcrossbow_die3 ()
{
	QCPP_ENTERF(13458, 2);
	// void() ad_dcrossbow_die3 =[ $death3, ad_dcrossbow_die4 ] {ad_monster_check_gib();
	QCPP_STATE(227.0f, G->ad_dcrossbow_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	QSETF(G->self, fld::solid, 552858, 0.0f);
	qc::ad_ai_forward(7.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:590
void ad_dcrossbow_die4 ()
{
	QCPP_ENTERF(13459, 2);
	// void() ad_dcrossbow_die4 =[ $death4, ad_dcrossbow_die5 ] {};
	QCPP_STATE(228.0f, G->ad_dcrossbow_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:591
void ad_dcrossbow_die5 ()
{
	QCPP_ENTERF(13460, 2);
	// void() ad_dcrossbow_die5 =[ $death5, ad_dcrossbow_die6 ] {};
	QCPP_STATE(229.0f, G->ad_dcrossbow_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:592
void ad_dcrossbow_die6 ()
{
	QCPP_ENTERF(13461, 2);
	// void() ad_dcrossbow_die6 =[ $death6, ad_dcrossbow_die7 ] {};
	QCPP_STATE(230.0f, G->ad_dcrossbow_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:593
void ad_dcrossbow_die7 ()
{
	QCPP_ENTERF(13462, 2);
	// void() ad_dcrossbow_die7 =[ $death7, ad_dcrossbow_die8 ] {};
	QCPP_STATE(231.0f, G->ad_dcrossbow_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:594
void ad_dcrossbow_die8 ()
{
	QCPP_ENTERF(13463, 3);
	// void() ad_dcrossbow_die8 =[ $death8, ad_dcrossbow_die9 ] {ad_ai_forward(10);
	QCPP_STATE(232.0f, G->ad_dcrossbow_die9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(552873, 1, qct::ad_ai_forward);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_WOOD;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(552879, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:596
void ad_dcrossbow_die9 ()
{
	QCPP_ENTERF(13464, 3);
	// void() ad_dcrossbow_die9 =[ $death9, ad_dcrossbow_die10 ] {ad_ai_forward(11);};
	QCPP_STATE(233.0f, G->ad_dcrossbow_die10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(552883, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:597
void ad_dcrossbow_die10 ()
{
	QCPP_ENTERF(13465, 2);
	// void() ad_dcrossbow_die10 =[ $death10, ad_dcrossbow_die11 ] {ad_monster_death_postcheck();};
	QCPP_STATE(234.0f, G->ad_dcrossbow_die11);
	QCPP_CALL(552886, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:598
void ad_dcrossbow_die11 ()
{
	QCPP_ENTERF(13466, 2);
	// void() ad_dcrossbow_die11 =[ $death11, ad_dcrossbow_die11 ] {ad_monster_deadbody_check();};
	QCPP_STATE(235.0f, G->ad_dcrossbow_die11);
	QCPP_CALL(552889, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:600
void ad_dcrossbow_dieb1 ()
{
	QCPP_ENTERF(13467, 2);
	// void() ad_dcrossbow_dieb1 =[ $deathb1, ad_dcrossbow_dieb2 ] {};
	QCPP_STATE(236.0f, G->ad_dcrossbow_dieb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:601
void ad_dcrossbow_dieb2 ()
{
	QCPP_ENTERF(13468, 2);
	// void() ad_dcrossbow_dieb2 =[ $deathb2, ad_dcrossbow_dieb3 ] {ad_monster_check_gib();};
	QCPP_STATE(237.0f, G->ad_dcrossbow_dieb3);
	QCPP_CALL(552894, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:602
void ad_dcrossbow_dieb3 ()
{
	QCPP_ENTERF(13469, 2);
	// void() ad_dcrossbow_dieb3 =[ $deathb3, ad_dcrossbow_dieb4 ] {ad_monster_check_gib();
	QCPP_STATE(238.0f, G->ad_dcrossbow_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 552898, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:604
void ad_dcrossbow_dieb4 ()
{
	QCPP_ENTERF(13470, 2);
	// void() ad_dcrossbow_dieb4 =[ $deathb4, ad_dcrossbow_dieb5 ] {};
	QCPP_STATE(239.0f, G->ad_dcrossbow_dieb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:605
void ad_dcrossbow_dieb5 ()
{
	QCPP_ENTERF(13471, 2);
	// void() ad_dcrossbow_dieb5 =[ $deathb5, ad_dcrossbow_dieb6 ] {};
	QCPP_STATE(240.0f, G->ad_dcrossbow_dieb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:606
void ad_dcrossbow_dieb6 ()
{
	QCPP_ENTERF(13472, 2);
	// void() ad_dcrossbow_dieb6 =[ $deathb6, ad_dcrossbow_dieb7 ] {};
	QCPP_STATE(241.0f, G->ad_dcrossbow_dieb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:607
void ad_dcrossbow_dieb7 ()
{
	QCPP_ENTERF(13473, 7);
	// void() ad_dcrossbow_dieb7 =[ $deathb7, ad_dcrossbow_dieb8 ] {
	QCPP_STATE(242.0f, G->ad_dcrossbow_dieb8);
	// sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);};
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = G->ad_GIB_SOUND_WOOD;
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(552913, 5, qct::sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:609
void ad_dcrossbow_dieb8 ()
{
	QCPP_ENTERF(13474, 2);
	// void() ad_dcrossbow_dieb8 =[ $deathb8, ad_dcrossbow_dieb9 ] {};
	QCPP_STATE(243.0f, G->ad_dcrossbow_dieb9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:610
void ad_dcrossbow_dieb9 ()
{
	QCPP_ENTERF(13475, 2);
	// void() ad_dcrossbow_dieb9 =[ $deathb9, ad_dcrossbow_dieb10 ] {};
	QCPP_STATE(244.0f, G->ad_dcrossbow_dieb10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:611
void ad_dcrossbow_dieb10 ()
{
	QCPP_ENTERF(13476, 2);
	// void() ad_dcrossbow_dieb10 =[ $deathb10, ad_dcrossbow_dieb11 ] {};
	QCPP_STATE(245.0f, G->ad_dcrossbow_dieb11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:612
void ad_dcrossbow_dieb11 ()
{
	QCPP_ENTERF(13477, 2);
	// void() ad_dcrossbow_dieb11 =[ $deathb11, ad_dcrossbow_dieb12 ] {};
	QCPP_STATE(246.0f, G->ad_dcrossbow_dieb12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:613
void ad_dcrossbow_dieb12 ()
{
	QCPP_ENTERF(13478, 2);
	// void() ad_dcrossbow_dieb12 =[ $deathb12, ad_dcrossbow_dieb13 ] {};
	QCPP_STATE(247.0f, G->ad_dcrossbow_dieb13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:614
void ad_dcrossbow_dieb13 ()
{
	QCPP_ENTERF(13479, 2);
	// void() ad_dcrossbow_dieb13 =[ $deathb13, ad_dcrossbow_dieb14 ] {};
	QCPP_STATE(248.0f, G->ad_dcrossbow_dieb14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:615
void ad_dcrossbow_dieb14 ()
{
	QCPP_ENTERF(13480, 2);
	// void() ad_dcrossbow_dieb14 =[ $deathb14, ad_dcrossbow_dieb15 ] {};
	QCPP_STATE(249.0f, G->ad_dcrossbow_dieb15);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:616
void ad_dcrossbow_dieb15 ()
{
	QCPP_ENTERF(13481, 2);
	// void() ad_dcrossbow_dieb15 =[ $deathb15, ad_dcrossbow_dieb16 ] {};
	QCPP_STATE(250.0f, G->ad_dcrossbow_dieb16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:617
void ad_dcrossbow_dieb16 ()
{
	QCPP_ENTERF(13482, 2);
	// void() ad_dcrossbow_dieb16 =[ $deathb16, ad_dcrossbow_dieb17 ] {};
	QCPP_STATE(251.0f, G->ad_dcrossbow_dieb17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:618
void ad_dcrossbow_dieb17 ()
{
	QCPP_ENTERF(13483, 2);
	// void() ad_dcrossbow_dieb17 =[ $deathb17, ad_dcrossbow_dieb18 ] {};
	QCPP_STATE(252.0f, G->ad_dcrossbow_dieb18);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:619
void ad_dcrossbow_dieb18 ()
{
	QCPP_ENTERF(13484, 2);
	// void() ad_dcrossbow_dieb18 =[ $deathb18, ad_dcrossbow_dieb19 ] {};
	QCPP_STATE(253.0f, G->ad_dcrossbow_dieb19);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:620
void ad_dcrossbow_dieb19 ()
{
	QCPP_ENTERF(13485, 2);
	// void() ad_dcrossbow_dieb19 =[ $deathb19, ad_dcrossbow_dieb20 ] {ad_monster_death_postcheck();};
	QCPP_STATE(254.0f, G->ad_dcrossbow_dieb20);
	QCPP_CALL(552938, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:621
void ad_dcrossbow_dieb20 ()
{
	QCPP_ENTERF(13486, 2);
	// void() ad_dcrossbow_dieb20 =[ $deathb20, ad_dcrossbow_dieb20 ] {ad_monster_deadbody_check();};
	QCPP_STATE(255.0f, G->ad_dcrossbow_dieb20);
	QCPP_CALL(552941, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:624
void ad_dcrossbow_die ()
{
	QCPP_ENTERF(13487, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// sound (self, ad_CHAN_WEAPON, ad_SOUND_EMPTY, 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, G->ad_SOUND_EMPTY, 1.0f, G->TRUE_);
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "knight/kdeath.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55557, "knight/kdeath.wav"), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dcrossbow_die1 ();
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_dcrossbow_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_dcrossbow_dieb1 ();
		qc::ad_dcrossbow_dieb1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:641
void ad_dcrossbow_crossbow_sound ()
{
	QCPP_ENTERF(13488, 6);
	// sound (self, ad_CHAN_WEAPON, "weapons/crossbow_swipe.wav", 1, ad_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(68890, "weapons/crossbow_swipe.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(552970, 5, qct::sound);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dcrossbow.qc:649
void ad_monster_dcrossbow ()
{
	QCPP_ENTERF(13489, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (VR_HUM_Replace(VR_HUM_V_CROSSBOW)) return; // AD support: an armed humanoid with its gun (vr_humrepl.qc; vr_agrunt_repl_variants)
	t0 = qc::VR_HUM_Replace(G->FL_CLIENT_) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_dcrossbow.mdl";   // crossbow guy
	QSETI(G->self, fld::mdl, 552981, QSTR(68891, "progs/mon_dcrossbow.mdl"));
	// self.ad_headmdl = "progs/h_dcrossbow.mdl";
	QSETI(G->self, fld::ad_headmdl, 552983, QSTR(68892, "progs/h_dcrossbow.mdl"));
	// self.ad_gib1mdl = "progs/w_dcrossbow.mdl";   // Unique weapon
	QSETI(G->self, fld::ad_gib1mdl, 552985, QSTR(68893, "progs/w_dcrossbow.mdl"));
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl";  // left foot
	QSETI(G->self, fld::ad_gib2mdl, 552987, QSTR(68455, "progs/gib_knfoot_l.mdl"));
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl";  // right foot
	QSETI(G->self, fld::ad_gib3mdl, 552989, QSTR(68456, "progs/gib_knfoot_r.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_BOLT1);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_BOLT1);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	QSETF(G->self, fld::ad_gib1sound, 553003, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib2mdl, 553008, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib3mdl, 553013, G->ad_string_null);
	}
	// self.ad_idle_sound = "dknight/dcross_idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 553015, QSTR(68894, "dknight/dcross_idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_idle_soundcom = "dknight/dcross_idlecom.wav";
	QSETI(G->self, fld::ad_idle_soundcom, 553019, QSTR(68895, "dknight/dcross_idlecom.wav"));
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_soundcom));
	// self.ad_pain_sound = "knight/khurt.wav";
	QSETI(G->self, fld::ad_pain_sound, 553023, QSTR(55558, "knight/khurt.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound ("knight/kdeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55557, "knight/kdeath.wav"));
	// precache_sound ("weapons/bolt_hit1.wav");
	QBUILTIN(qb::precache_sound, QSTR(67636, "weapons/bolt_hit1.wav"));
	// precache_sound ("weapons/bolt_hit2.wav");
	QBUILTIN(qb::precache_sound, QSTR(67642, "weapons/bolt_hit2.wav"));
	// precache_sound ("weapons/bolt_hit3.wav");
	QBUILTIN(qb::precache_sound, QSTR(67643, "weapons/bolt_hit3.wav"));
	// precache_sound ("weapons/bolt_hit4.wav");
	QBUILTIN(qb::precache_sound, QSTR(67637, "weapons/bolt_hit4.wav"));
	// precache_sound ("weapons/crossbow_fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(68889, "weapons/crossbow_fire.wav"));
	// precache_sound ("weapons/crossbow_swipe.wav");
	QBUILTIN(qb::precache_sound, QSTR(68890, "weapons/crossbow_swipe.wav"));
	// self.ad_meleehitsound = "weapons/crossbow_hit1.wav";
	QSETI(G->self, fld::ad_meleehitsound, 553041, QSTR(68896, "weapons/crossbow_hit1.wav"));
	// precache_sound (self.ad_meleehitsound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_meleehitsound));
	// self.ad_sight_sound = "weapons/crossbow_rdy.wav";
	QSETI(G->self, fld::ad_sight_sound, 553045, QSTR(68897, "weapons/crossbow_rdy.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 553053, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_BOLT2); // Green poison bolt
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_BOLT2);
		// self.skin = self.ad_exactskin = 1;  // Greener Green+++ Skin!?!
		QSETF(G->self, fld::ad_exactskin, 553057, 1.0f);
		QSETF(G->self, fld::skin, 553059, 1.0f);
	}
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 553061, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 553063, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_SHORT;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 553068, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	}
	// if (self.health < 1) self.health = 75;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 553073, 75.0f);
	}
	// self.ad_gibhealth = -25;    // Can be gib from a rocket/grenade
	QSETF(G->self, fld::ad_gibhealth, 553075, -25.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 553077, 0.0f);
	// self.ad_pain_flinch = 40;
	QSETF(G->self, fld::ad_pain_flinch, 553079, 40.0f);
	// self.ad_pain_longanim = ad_TRUE;
	QSETF(G->self, fld::ad_pain_longanim, 553081, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	QSETF(G->self, fld::ad_steptype, 553083, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_weaponstate = ad_CROSS_DOWN;  // Maintain crossbow state
	QSETF(G->self, fld::ad_weaponstate, 553085, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;   // Smash contact
	QSETF(G->self, fld::ad_meleecontact, 553087, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEFRONT; // Smash attack
	QSETF(G->self, fld::ad_meleerange, 553089, G->ad_PARTICLE_STYLE_FLAMES);
	// self.ad_attack_offset = '20 12 28'; // Where to fire bolt from
	QSETV3(G->self, fld::ad_attack_offset, 553091, glm::vec3(20.0f, 12.0f, 28.0f));
	// self.ad_deathstring = " was skewered by a Crossbow Knight\n";
	QSETI(G->self, fld::ad_deathstring, 553093, QSTR(68902, " was skewered by a Crossbow Knight\n"));
	// if (self.spawnflags & ad_MON_DCROSSSNIPER)
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.ad_enemymaxdist = ad_TRUE;
		QSETF(G->self, fld::ad_enemymaxdist, 553099, G->TRUE_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 553101, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 553103, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 553105, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 553107, 0.0f);
	// self.ad_th_checkattack = ad_DCrossCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 553109, G->ad_DCrossCheckAttack);
	// self.ad_th_stand = ad_dcrossbow_stand1;
	QSETI(G->self, fld::ad_th_stand, 553111, G->ad_dcrossbow_stand1);
	// self.ad_th_walk = ad_dcrossbow_walk1;
	QSETI(G->self, fld::ad_th_walk, 553113, G->ad_dcrossbow_walk1);
	// self.ad_th_run = ad_dcrossbow_run1;
	QSETI(G->self, fld::ad_th_run, 553115, G->ad_dcrossbow_run1);
	// self.ad_th_melee = ad_dcrossbow_melee;
	QSETI(G->self, fld::ad_th_melee, 553117, G->ad_dcrossbow_melee);
	// self.ad_th_missile = ad_dcrossbow_ready1;
	QSETI(G->self, fld::ad_th_missile, 553119, G->ad_dcrossbow_ready1);
	// self.ad_th_slide = ad_dcrossbow_checkslide;
	QSETI(G->self, fld::ad_th_slide, 553121, G->ad_dcrossbow_checkslide);
	// self.ad_th_pain = ad_dcrossbow_pain;
	QSETI(G->self, fld::ad_th_pain, 553123, G->ad_dcrossbow_pain);
	// self.ad_th_die = ad_dcrossbow_die;
	QSETI(G->self, fld::ad_th_die, 553125, G->ad_dcrossbow_die);
	// self.ad_classtype = ad_CT_MONDCROSS;
	QSETF(G->self, fld::ad_classtype, 553127, G->ad_CT_MONDCROSS);
	// self.ad_classgroup = ad_CG_KNIGHT;
	QSETF(G->self, fld::ad_classgroup, 553129, G->ad_CG_KNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 553131, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void VR_ADKnightBoltSpeed ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::VR_ADKnightBoltSpeed ();
}
void ad_dcrossbow_standA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA12 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA13 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA14 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA15 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA16 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA17 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA18 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA19 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA20 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA21 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standA22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standA22 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB12 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB13 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB14 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB15 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB16 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB17 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB18 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB19 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standB20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standB20 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC12 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC13 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC14 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC15 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC16 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC17 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC18 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standC19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standC19 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD12 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD13 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD14 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD15 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD16 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD17 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD18 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD19 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD20 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD21 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD22 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD23 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD23 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD24 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD25 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD25 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD26 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD27 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD27 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD28 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD29 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD29 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standD30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standD30 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE12 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE13 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE14 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE15 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE16 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE17 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE18 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE19 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE20 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standE21 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standE21 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_standF11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_standF11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stand1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stand2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stand3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stand4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stand5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stand6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stand7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stand8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stand9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stand10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk12 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk13 ();
	QCPP_DONEG();
}
void ad_dcrossbow_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_walk14 ();
	QCPP_DONEG();
}
void ad_dcrossbow_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_run1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_run2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_run3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_run4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_run5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_run6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stop1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stop1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stop2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stop2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stop3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stop3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stop4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stop4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stop5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stop5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stop6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stop6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_stop7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_stop7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_shot ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_shot ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire12 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire13 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire14 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire15 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire16 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire18 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire20 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire22 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire22 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire24 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire24 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire26 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire26 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire28 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire28 ();
	QCPP_DONEG();
}
void ad_dcrossbow_fire30 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_fire30 ();
	QCPP_DONEG();
}
void ad_dcrossbow_checkattack ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_checkattack ();
	QCPP_DONEG();
}
void ad_dcrossbow_slide1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slide1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slide2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slide2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slide3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slide3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slide4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slide4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slide5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slide5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slide6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slide6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slide7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slide7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slide8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slide8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slideup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slideup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slideup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slideup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slideup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slideup6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slideup7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slideup7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_checkslide ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_checkslide ();
	QCPP_DONEG();
}
void ad_dcrossbow_hold1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_hold1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_hold2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_hold2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_hold3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_hold3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_hold4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_hold4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_hold5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_hold5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_hold6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_hold6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_ready1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_ready1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_ready2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_ready2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_ready3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_ready3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_ready4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_ready4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_ready5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_ready5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_ready6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_ready6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_ready7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_ready7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_slice11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_slice11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_smash11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_melee ();
	QCPP_DONEG();
}
void ad_dcrossbow_checkmelee ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_checkmelee ();
	QCPP_DONEG();
}
void ad_dcrossbow_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painA1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painA2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painA3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painA4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painA5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_painD11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_painD11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_dcrossbow_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb1 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb2 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb3 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb4 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb5 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb6 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb7 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb8 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb9 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb10 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb11 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb12 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb13 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb14 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb15 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb16 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb17 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb18 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb19 ();
	QCPP_DONEG();
}
void ad_dcrossbow_dieb20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_dieb20 ();
	QCPP_DONEG();
}
void ad_dcrossbow_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_die ();
	QCPP_DONEG();
}
void ad_dcrossbow_crossbow_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_dcrossbow_crossbow_sound ();
	QCPP_DONEG();
}
void ad_monster_dcrossbow ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_dcrossbow ();
	QCPP_DONEG();
}
} // namespace qct
