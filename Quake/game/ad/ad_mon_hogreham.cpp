// ad_mon_hogreham.cpp -- the game code of QuakeC's ad/ad_mon_hogreham.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hogreham.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon_hogre.h"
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
constexpr int ad_meleehitsound = 3456;
constexpr int ad_meleecontact = 3457;
constexpr int finalangle = 524;
constexpr int ad_attack_state = 3032;
constexpr int think = 44;
constexpr int ad_pain_finished = 3035;
constexpr int lip = 528;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_elev = 3400;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib4mdl = 3784;
constexpr int ad_gib1sound = 3794;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_soundcom = 3509;
constexpr int ad_death_sound = 3497;
constexpr int ad_pain_sound = 3495;
constexpr int ad_sight_sound = 3512;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gib1skin = 3786;
constexpr int skin = 31;
constexpr int ad_gibtype = 3819;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int ad_attack_explosive = 3447;
constexpr int ad_meleerange = 3454;
constexpr int ad_movespeed = 3089;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_die = 3029;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_wakeup = 3389;
constexpr int ammo_rockets = 56;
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

// ad/ad_mon_hogreham.qc:73
void ad_hogreham_stand1 ()
{
	QCPP_ENTERF(16248, 2);
	// void() ad_hogreham_stand1 =[ $stand1, ad_hogreham_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_hogreham_stand2);
	QCPP_CALL(571995, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(571996, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:74
void ad_hogreham_stand2 ()
{
	QCPP_ENTERF(16249, 2);
	// void() ad_hogreham_stand2 =[ $stand2, ad_hogreham_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_hogreham_stand3);
	QCPP_CALL(571999, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:75
void ad_hogreham_stand3 ()
{
	QCPP_ENTERF(16250, 2);
	// void() ad_hogreham_stand3 =[ $stand3, ad_hogreham_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_hogreham_stand4);
	QCPP_CALL(572002, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:76
void ad_hogreham_stand4 ()
{
	QCPP_ENTERF(16251, 2);
	// void() ad_hogreham_stand4 =[ $stand4, ad_hogreham_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_hogreham_stand5);
	QCPP_CALL(572005, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:77
void ad_hogreham_stand5 ()
{
	QCPP_ENTERF(16252, 2);
	// void() ad_hogreham_stand5 =[ $stand5, ad_hogreham_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_hogreham_stand6);
	QCPP_CALL(572008, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:78
void ad_hogreham_stand6 ()
{
	QCPP_ENTERF(16253, 2);
	// void() ad_hogreham_stand6 =[ $stand6, ad_hogreham_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_hogreham_stand7);
	QCPP_CALL(572011, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:79
void ad_hogreham_stand7 ()
{
	QCPP_ENTERF(16254, 2);
	// void() ad_hogreham_stand7 =[ $stand7, ad_hogreham_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_hogreham_stand8);
	QCPP_CALL(572014, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:80
void ad_hogreham_stand8 ()
{
	QCPP_ENTERF(16255, 2);
	// void() ad_hogreham_stand8 =[ $stand8, ad_hogreham_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_hogreham_stand1);
	QCPP_CALL(572017, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:83
void ad_hogreham_walk1 ()
{
	QCPP_ENTERF(16256, 3);
	// void() ad_hogreham_walk1 =[ $walk1,  ad_hogreham_walk2 ] {ad_ai_walk(4);};
	QCPP_STATE(8.0f, G->ad_hogreham_walk2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572021, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:84
void ad_hogreham_walk2 ()
{
	QCPP_ENTERF(16257, 3);
	// void() ad_hogreham_walk2 =[ $walk2,  ad_hogreham_walk3 ] {ad_ai_walk(4);};
	QCPP_STATE(9.0f, G->ad_hogreham_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572025, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:85
void ad_hogreham_walk3 ()
{
	QCPP_ENTERF(16258, 2);
	// void() ad_hogreham_walk3 =[ $walk3,  ad_hogreham_walk4 ] {ad_monster_idle_sound(); ad_ai_walk(4);};
	QCPP_STATE(10.0f, G->ad_hogreham_walk4);
	QCPP_CALL(572028, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572030, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:86
void ad_hogreham_walk4 ()
{
	QCPP_ENTERF(16259, 3);
	// void() ad_hogreham_walk4 =[ $walk4,  ad_hogreham_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(11.0f, G->ad_hogreham_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572034, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:87
void ad_hogreham_walk5 ()
{
	QCPP_ENTERF(16260, 3);
	// void() ad_hogreham_walk5 =[ $walk5,  ad_hogreham_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(12.0f, G->ad_hogreham_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572038, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:88
void ad_hogreham_walk6 ()
{
	QCPP_ENTERF(16261, 3);
	// void() ad_hogreham_walk6 =[ $walk6,  ad_hogreham_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(13.0f, G->ad_hogreham_walk7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572042, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572044, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:89
void ad_hogreham_walk7 ()
{
	QCPP_ENTERF(16262, 3);
	// void() ad_hogreham_walk7 =[ $walk7,  ad_hogreham_walk8 ] {ad_ai_walk(4);};
	QCPP_STATE(14.0f, G->ad_hogreham_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572048, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:90
void ad_hogreham_walk8 ()
{
	QCPP_ENTERF(16263, 3);
	// void() ad_hogreham_walk8 =[ $walk8,  ad_hogreham_walk9 ] {ad_ai_walk(4);};
	QCPP_STATE(15.0f, G->ad_hogreham_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572052, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:91
void ad_hogreham_walk9 ()
{
	QCPP_ENTERF(16264, 3);
	// void() ad_hogreham_walk9 =[ $walk9,  ad_hogreham_walk10 ] {ad_ai_walk(4);};
	QCPP_STATE(16.0f, G->ad_hogreham_walk10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572056, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:92
void ad_hogreham_walk10 ()
{
	QCPP_ENTERF(16265, 3);
	// void() ad_hogreham_walk10 =[ $walk10, ad_hogreham_walk11 ] {ad_ai_walk(4);};
	QCPP_STATE(17.0f, G->ad_hogreham_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572060, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:93
void ad_hogreham_walk11 ()
{
	QCPP_ENTERF(16266, 3);
	// void() ad_hogreham_walk11 =[ $walk11, ad_hogreham_walk12 ] {ad_ai_walk(4);};
	QCPP_STATE(18.0f, G->ad_hogreham_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572064, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:94
void ad_hogreham_walk12 ()
{
	QCPP_ENTERF(16267, 3);
	// void() ad_hogreham_walk12 =[ $walk12, ad_hogreham_walk1 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(3);};
	QCPP_STATE(19.0f, G->ad_hogreham_walk1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572068, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572070, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:97
void ad_hogreham_run1 ()
{
	QCPP_ENTERF(16268, 2);
	// void() ad_hogreham_run1 =[ $run1,  ad_hogreham_run2 ] {ad_monster_idle_sound(); ad_ai_run(8);};
	QCPP_STATE(20.0f, G->ad_hogreham_run2);
	QCPP_CALL(572073, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572075, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:98
void ad_hogreham_run2 ()
{
	QCPP_ENTERF(16269, 3);
	// void() ad_hogreham_run2 =[ $run2,  ad_hogreham_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(13);};
	QCPP_STATE(21.0f, G->ad_hogreham_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572079, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(572081, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:99
void ad_hogreham_run3 ()
{
	QCPP_ENTERF(16270, 3);
	// void() ad_hogreham_run3 =[ $run3,  ad_hogreham_run4 ] {ad_ai_run(13);};
	QCPP_STATE(22.0f, G->ad_hogreham_run4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(572085, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:100
void ad_hogreham_run4 ()
{
	QCPP_ENTERF(16271, 3);
	// void() ad_hogreham_run4 =[ $run4,  ad_hogreham_run5 ] {ad_ai_run(13);};
	QCPP_STATE(23.0f, G->ad_hogreham_run5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(572089, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:101
void ad_hogreham_run5 ()
{
	QCPP_ENTERF(16272, 3);
	// void() ad_hogreham_run5 =[ $run5,  ad_hogreham_run6 ] {ad_ai_run(8);};
	QCPP_STATE(24.0f, G->ad_hogreham_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572093, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:102
void ad_hogreham_run6 ()
{
	QCPP_ENTERF(16273, 3);
	// void() ad_hogreham_run6 =[ $run6,  ad_hogreham_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(16);};
	QCPP_STATE(25.0f, G->ad_hogreham_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572097, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(572099, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:103
void ad_hogreham_run7 ()
{
	QCPP_ENTERF(16274, 3);
	// void() ad_hogreham_run7 =[ $run7,  ad_hogreham_run8 ] {ad_ai_run(18);};
	QCPP_STATE(26.0f, G->ad_hogreham_run8);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(572103, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:104
void ad_hogreham_run8 ()
{
	QCPP_ENTERF(16275, 3);
	// void() ad_hogreham_run8 =[ $run8,  ad_hogreham_run1 ] {ad_ai_run(13);};
	QCPP_STATE(27.0f, G->ad_hogreham_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(572107, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:109
void ad_hogreham_swing1 ()
{
	QCPP_ENTERF(16276, 3);
	// void() ad_hogreham_swing1 =[ $swing1, ad_hogreham_swing2 ] {ad_ai_charge(4);};
	QCPP_STATE(28.0f, G->ad_hogreham_swing2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572111, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:110
void ad_hogreham_swing2 ()
{
	QCPP_ENTERF(16277, 3);
	// void() ad_hogreham_swing2 =[ $swing2, ad_hogreham_swing3 ] {ad_ai_charge(8);ad_hogreham_sound(4);};
	QCPP_STATE(29.0f, G->ad_hogreham_swing3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572115, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572117, 1, qct::ad_hogreham_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:111
void ad_hogreham_swing3 ()
{
	QCPP_ENTERF(16278, 3);
	// void() ad_hogreham_swing3 =[ $swing3, ad_hogreham_swing4 ] {ad_ai_charge(8);};
	QCPP_STATE(30.0f, G->ad_hogreham_swing4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572121, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:112
void ad_hogreham_swing4 ()
{
	QCPP_ENTERF(16279, 3);
	// void() ad_hogreham_swing4 =[ $swing4, ad_hogreham_swing5 ] {ad_ai_charge(8);};
	QCPP_STATE(31.0f, G->ad_hogreham_swing5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572125, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:113
void ad_hogreham_swing5 ()
{
	QCPP_ENTERF(16280, 3);
	// void() ad_hogreham_swing5 =[ $swing5, ad_hogreham_swing6 ] {ad_ai_charge(12);};
	QCPP_STATE(32.0f, G->ad_hogreham_swing6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(572129, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:114
void ad_hogreham_swing6 ()
{
	QCPP_ENTERF(16281, 3);
	// void() ad_hogreham_swing6 =[ $swing6, ad_hogreham_swing7 ] {ad_ai_forward(14);
	QCPP_STATE(33.0f, G->ad_hogreham_swing7);
	qc::ad_ai_forward(14.0f);
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	QSETI(G->self, fld::ad_meleehitsound, 572134, G->ad_GIB_SOUND_HEAVY);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);self.ad_meleecontact = ad_FALSE;
	QSETF(G->self, fld::ad_meleecontact, 572136, G->TRUE_);
	qc::ad_ai_meleesmash(20.0f);
	QSETF(G->self, fld::ad_meleecontact, 572140, 0.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:118
void ad_hogreham_swing7 ()
{
	QCPP_ENTERF(16282, 3);
	// void() ad_hogreham_swing7 =[ $swing7, ad_hogreham_swing8 ] {ad_ai_forward(7);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(34.0f, G->ad_hogreham_swing8);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(572145, 1, qct::ad_ai_forward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572147, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:119
void ad_hogreham_swing8 ()
{
	QCPP_ENTERF(16283, 3);
	// void() ad_hogreham_swing8 =[ $swing8, ad_hogreham_swing9 ] {ad_ai_forward(3);};
	QCPP_STATE(35.0f, G->ad_hogreham_swing9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572151, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:120
void ad_hogreham_swing9 ()
{
	QCPP_ENTERF(16284, 3);
	// void() ad_hogreham_swing9 =[ $swing9, ad_hogreham_swing10 ] {ad_ai_forward(3);};
	QCPP_STATE(36.0f, G->ad_hogreham_swing10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572155, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:121
void ad_hogreham_swing10 ()
{
	QCPP_ENTERF(16285, 3);
	// void() ad_hogreham_swing10 =[ $swing10, ad_hogreham_swing11 ] {ad_ai_forward(3);};
	QCPP_STATE(37.0f, G->ad_hogreham_swing11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572159, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:122
void ad_hogreham_swing11 ()
{
	QCPP_ENTERF(16286, 3);
	// void() ad_hogreham_swing11 =[ $swing11, ad_hogreham_swing12 ] {ad_ai_forward(3);};
	QCPP_STATE(38.0f, G->ad_hogreham_swing12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572163, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:123
void ad_hogreham_swing12 ()
{
	QCPP_ENTERF(16287, 2);
	// void() ad_hogreham_swing12 =[ $swing12, ad_hogreham_swing13 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(39.0f, G->ad_hogreham_swing13);
	QCPP_CALL(572166, 0, qct::ad_ai_face);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572168, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:124
void ad_hogreham_swing13 ()
{
	QCPP_ENTERF(16288, 2);
	// void() ad_hogreham_swing13 =[ $swing13, ad_hogreham_swing14 ] {ad_ai_face();};
	QCPP_STATE(40.0f, G->ad_hogreham_swing14);
	QCPP_CALL(572171, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:125
void ad_hogreham_swing14 ()
{
	QCPP_ENTERF(16289, 2);
	// void() ad_hogreham_swing14 =[ $swing14, ad_hogreham_run1 ] {ad_ai_face();};
	QCPP_STATE(41.0f, G->ad_hogreham_run1);
	QCPP_CALL(572174, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:128
void ad_hogreham_smash1 ()
{
	QCPP_ENTERF(16290, 3);
	// void() ad_hogreham_smash1 =[ $smash1, ad_hogreham_smash2 ] {ad_ai_charge(10);};
	QCPP_STATE(42.0f, G->ad_hogreham_smash2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(572178, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:129
void ad_hogreham_smash2 ()
{
	QCPP_ENTERF(16291, 3);
	// void() ad_hogreham_smash2 =[ $smash2, ad_hogreham_smash3 ] {ad_ai_charge(10);ad_hogreham_sound(4);};
	QCPP_STATE(43.0f, G->ad_hogreham_smash3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(572182, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572184, 1, qct::ad_hogreham_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:130
void ad_hogreham_smash3 ()
{
	QCPP_ENTERF(16292, 3);
	// void() ad_hogreham_smash3 =[ $smash3, ad_hogreham_smash4 ] {ad_ai_charge(10);};
	QCPP_STATE(44.0f, G->ad_hogreham_smash4);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(572188, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:131
void ad_hogreham_smash4 ()
{
	QCPP_ENTERF(16293, 3);
	// void() ad_hogreham_smash4 =[ $smash4, ad_hogreham_smash5 ] {ad_ai_charge(8);};
	QCPP_STATE(45.0f, G->ad_hogreham_smash5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572192, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:132
void ad_hogreham_smash5 ()
{
	QCPP_ENTERF(16294, 3);
	// void() ad_hogreham_smash5 =[ $smash5, ad_hogreham_smash6 ] {ad_ai_charge(6);};
	QCPP_STATE(46.0f, G->ad_hogreham_smash6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(572196, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:133
void ad_hogreham_smash6 ()
{
	QCPP_ENTERF(16295, 2);
	// void() ad_hogreham_smash6 =[ $smash6, ad_hogreham_smash7 ] {ad_ai_face();};
	QCPP_STATE(47.0f, G->ad_hogreham_smash7);
	QCPP_CALL(572199, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:134
void ad_hogreham_smash7 ()
{
	QCPP_ENTERF(16296, 2);
	// void() ad_hogreham_smash7 =[ $smash7, ad_hogreham_smash8 ] {ad_ai_face();};
	QCPP_STATE(48.0f, G->ad_hogreham_smash8);
	QCPP_CALL(572202, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:135
void ad_hogreham_smash8 ()
{
	QCPP_ENTERF(16297, 2);
	// void() ad_hogreham_smash8 =[ $smash8, ad_hogreham_smash9 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(49.0f, G->ad_hogreham_smash9);
	QCPP_CALL(572205, 0, qct::ad_ai_face);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572207, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:136
void ad_hogreham_smash9 ()
{
	QCPP_ENTERF(16298, 2);
	// void() ad_hogreham_smash9 =[ $smash9, ad_hogreham_smash10 ] {ad_ai_face();};
	QCPP_STATE(50.0f, G->ad_hogreham_smash10);
	QCPP_CALL(572210, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:137
void ad_hogreham_smash10 ()
{
	QCPP_ENTERF(16299, 2);
	glm::vec3 v0;
	// void() ad_hogreham_smash10 =[ $smash10, ad_hogreham_smash11 ] {ad_ai_face();
	QCPP_STATE(51.0f, G->ad_hogreham_smash11);
	qc::ad_ai_face();
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	QSETI(G->self, fld::ad_meleehitsound, 572214, G->ad_GIB_SOUND_HEAVY);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);self.ad_meleecontact = ad_FALSE;
	QSETF(G->self, fld::ad_meleecontact, 572216, G->TRUE_);
	qc::ad_ai_meleesmash(30.0f);
	QSETF(G->self, fld::ad_meleecontact, 572220, 0.0f);
	// makevectors (self.angles);    // Put impact infront of ogre
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.finalangle = self.origin + (v_forward * 56) + (-v_up * 22);
	v0 = E(G->self)->origin + (G->v_forward * 56.0f);
	QSETV3(G->self, fld::finalangle, 572230, v0 + ((glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up) * 22.0f));
	// ad_particle_explode(self.finalangle, 24, 0.5, ad_PARTICLE_BURST_FIRE, ad_PARTICLE_BURST_SHOCKWAVE);
	qc::ad_particle_explode(E(G->self)->finalangle, 24.0f, 0.5f, G->FL_MONSTER_, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// sound (self, ad_CHAN_WEAPON, "ogre/ham_hit.wav", 1, ad_ATTN_IDLE);
	qc::sound(G->self, G->TRUE_, QSTR(69224, "ogre/ham_hit.wav"), 1.0f, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:145
void ad_hogreham_smash11 ()
{
	QCPP_ENTERF(16300, 2);
	// void() ad_hogreham_smash11 =[ $smash11, ad_hogreham_smash12 ] {};
	QCPP_STATE(52.0f, G->ad_hogreham_smash12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:146
void ad_hogreham_smash12 ()
{
	QCPP_ENTERF(16301, 2);
	// void() ad_hogreham_smash12 =[ $smash12, ad_hogreham_smash13 ] {};
	QCPP_STATE(53.0f, G->ad_hogreham_smash13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:147
void ad_hogreham_smash13 ()
{
	QCPP_ENTERF(16302, 2);
	// void() ad_hogreham_smash13 =[ $smash13, ad_hogreham_smash14 ] {ad_ai_face();};
	QCPP_STATE(54.0f, G->ad_hogreham_smash14);
	QCPP_CALL(572250, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:148
void ad_hogreham_smash14 ()
{
	QCPP_ENTERF(16303, 2);
	// void() ad_hogreham_smash14 =[ $smash14, ad_hogreham_run1 ] {ad_ai_face();};
	QCPP_STATE(55.0f, G->ad_hogreham_run1);
	QCPP_CALL(572253, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:157
void ad_hogreham_slam1 ()
{
	QCPP_ENTERF(16304, 3);
	// void() ad_hogreham_slam1 =[ $slam1,  ad_hogreham_slam2 ] {ad_ai_charge(2);};
	QCPP_STATE(56.0f, G->ad_hogreham_slam2);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572257, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:158
void ad_hogreham_slam2 ()
{
	QCPP_ENTERF(16305, 3);
	// void() ad_hogreham_slam2 =[ $slam2,  ad_hogreham_slam3 ] {ad_ai_charge(2);};
	QCPP_STATE(57.0f, G->ad_hogreham_slam3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572261, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:159
void ad_hogreham_slam3 ()
{
	QCPP_ENTERF(16306, 3);
	// void() ad_hogreham_slam3 =[ $slam3,  ad_hogreham_slam4 ] {ad_ai_charge(2);};
	QCPP_STATE(58.0f, G->ad_hogreham_slam4);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572265, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:160
void ad_hogreham_slam4 ()
{
	QCPP_ENTERF(16307, 3);
	// void() ad_hogreham_slam4 =[ $slam4,  ad_hogreham_slam5 ] {ad_ai_charge(2);};
	QCPP_STATE(59.0f, G->ad_hogreham_slam5);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572269, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:161
void ad_hogreham_slam5 ()
{
	QCPP_ENTERF(16308, 3);
	// void() ad_hogreham_slam5 =[ $slam5,  ad_hogreham_slam6 ] {ad_ai_charge(3);};
	QCPP_STATE(60.0f, G->ad_hogreham_slam6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572273, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:162
void ad_hogreham_slam6 ()
{
	QCPP_ENTERF(16309, 3);
	// void() ad_hogreham_slam6 =[ $slam6,  ad_hogreham_slam7 ] {ad_ai_charge(3);};
	QCPP_STATE(61.0f, G->ad_hogreham_slam7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572277, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:163
void ad_hogreham_slam7 ()
{
	QCPP_ENTERF(16310, 2);
	// void() ad_hogreham_slam7 =[ $slam7,  ad_hogreham_slam8 ] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_hogreham_slam8);
	QCPP_CALL(572280, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:164
void ad_hogreham_slam8 ()
{
	QCPP_ENTERF(16311, 2);
	// void() ad_hogreham_slam8 =[ $slam8,  ad_hogreham_slam9 ] {ad_ai_face();};
	QCPP_STATE(63.0f, G->ad_hogreham_slam9);
	QCPP_CALL(572283, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:165
void ad_hogreham_slam9 ()
{
	QCPP_ENTERF(16312, 3);
	bool t0;
	// void() ad_hogreham_slam9 =[ $slam9,  ad_hogreham_slam10 ] {ad_ai_charge(6);
	QCPP_STATE(64.0f, G->ad_hogreham_slam10);
	qc::ad_ai_charge(6.0f);
	// if (random() < 0.2) sound (self, ad_CHAN_VOICE, self.ad_sight_sound, 1, ad_ATTN_IDLE);
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_sight_sound)), 1.0f, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_hogreham_sound(4);
	qc::ad_hogreham_sound(4.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:170
void ad_hogreham_slam10 ()
{
	QCPP_ENTERF(16313, 3);
	// void() ad_hogreham_slam10 =[ $slam10, ad_hogreham_slam11 ] {ad_ai_charge(8);};
	QCPP_STATE(65.0f, G->ad_hogreham_slam11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572303, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:171
void ad_hogreham_slam11 ()
{
	QCPP_ENTERF(16314, 3);
	// void() ad_hogreham_slam11 =[ $slam11, ad_hogreham_slam12 ] {ad_ai_charge(8);};
	QCPP_STATE(66.0f, G->ad_hogreham_slam12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(572307, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:172
void ad_hogreham_slam12 ()
{
	QCPP_ENTERF(16315, 3);
	// void() ad_hogreham_slam12 =[ $slam12, ad_hogreham_slam13 ] {ad_ai_charge(4);};
	QCPP_STATE(67.0f, G->ad_hogreham_slam13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572311, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:173
void ad_hogreham_slam13 ()
{
	QCPP_ENTERF(16316, 3);
	// void() ad_hogreham_slam13 =[ $slam13, ad_hogreham_slam14 ] {
	QCPP_STATE(68.0f, G->ad_hogreham_slam14);
	// ad_ai_chargenoturn(4); self.ad_meleehitsound = "ogre/ham_wave.wav";
	qc::ad_ai_chargenoturn(4.0f);
	QSETI(G->self, fld::ad_meleehitsound, 572316, QSTR(69225, "ogre/ham_wave.wav"));
	// ad_ai_shockwave(ad_MONAI_HAMMERIMPACT, ad_MONAI_HAMMERDAMAGE, ad_MONAI_HAMMERRADIUS, ad_MONAI_HAMMERFORWARD, ad_MONAI_HAMMERUP);
	qc::ad_ai_shockwave(G->ad_MONAI_HAMMERIMPACT, G->IID_LAVA_NAILGUN_, G->FL_ONGROUND_, G->VR_GRENSHOT_KNOCK_MIN_, G->VR_SHOVE_FRICTION_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:177
void ad_hogreham_slam14 ()
{
	QCPP_ENTERF(16317, 3);
	// void() ad_hogreham_slam14 =[ $slam14, ad_hogreham_slam15 ] {ad_ai_chargenoturn(3);};
	QCPP_STATE(69.0f, G->ad_hogreham_slam15);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572327, 1, qct::ad_ai_chargenoturn);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:178
void ad_hogreham_slam15 ()
{
	QCPP_ENTERF(16318, 2);
	// void() ad_hogreham_slam15 =[ $slam15, ad_hogreham_slam16 ] {};
	QCPP_STATE(70.0f, G->ad_hogreham_slam16);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:179
void ad_hogreham_slam16 ()
{
	QCPP_ENTERF(16319, 2);
	// void() ad_hogreham_slam16 =[ $slam16, ad_hogreham_slam17 ] {};
	QCPP_STATE(71.0f, G->ad_hogreham_slam17);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:180
void ad_hogreham_slam17 ()
{
	QCPP_ENTERF(16320, 5);
	int t0;
	// void() ad_hogreham_slam17 =[ $slam17, ad_hogreham_run1 ] {
	QCPP_STATE(72.0f, G->ad_hogreham_run1);
	// if (self.enemy.health > 1) {
	if (E(E(G->self)->enemy)->health > 1.0f)
	{
		// if (ad_visxray(self.enemy, self.view_ofs, self.enemy.view_ofs, ad_FALSE)) {
		t0 = QI(qc::ad_visxray(QI(QF(E(G->self)->enemy)), E(G->self)->view_ofs, E(E(G->self)->enemy)->view_ofs, G->cVR_OffHand) != 0.0f);
		if (t0)
		{
			// self.ad_attack_state = ad_AS_MISSILE;
			QSETF(G->self, fld::ad_attack_state, 572346, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
			// self.think = self.ad_th_missile;
			QSETI(G->self, fld::think, 572349, E(G->self)->ad_th_missile);
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:193
void ad_hogreham_melee ()
{
	QCPP_ENTERF(16321, 7);
	// self.ad_pain_finished = time + 2;
	QSETF(G->self, fld::ad_pain_finished, 572353, G->time + 2.0f);
	// if (self.spawnflags & ad_MON_HOGRE_METAL) ad_hogreham_slam1();
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		qc::ad_hogreham_slam1();
		// };
		QCPP_LEAVE(); return;
	}
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 572362, F(OFS_RETURN));
	// if (self.lip < 0.5) ad_hogreham_smash1();
	if (E(G->self)->lip < 0.5f)
	{
		qc::ad_hogreham_smash1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_hogreham_swing1();
	qc::ad_hogreham_swing1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:207
void ad_hogreham_shoot1 ()
{
	QCPP_ENTERF(16322, 2);
	// void() ad_hogreham_shoot1 =[ $shoot1,  ad_hogreham_shoot2 ] {ad_ai_face();
	QCPP_STATE(81.0f, G->ad_hogreham_shoot2);
	qc::ad_ai_face();
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound();
	F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed();
	QSETF(G->self, fld::ad_attack_speed, 572375, F(OFS_RETURN));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 572383, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:210
void ad_hogreham_shoot2 ()
{
	QCPP_ENTERF(16323, 2);
	// void() ad_hogreham_shoot2 =[ $shoot2,  ad_hogreham_shoot3 ] {ad_ai_face();
	QCPP_STATE(82.0f, G->ad_hogreham_shoot3);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 572394, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:212
void ad_hogreham_shoot3 ()
{
	QCPP_ENTERF(16324, 2);
	// void() ad_hogreham_shoot3 =[ $shoot3,  ad_hogreham_shoot4 ] {ad_ai_face();
	QCPP_STATE(83.0f, G->ad_hogreham_shoot4);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 572405, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:214
void ad_hogreham_shoot4 ()
{
	QCPP_ENTERF(16325, 2);
	// void() ad_hogreham_shoot4 =[ $shoot4,  ad_hogreham_shoot5 ] {ad_ai_face();
	QCPP_STATE(84.0f, G->ad_hogreham_shoot5);
	qc::ad_ai_face();
	// ad_MonsterFireGrenade(self.origin, self.enemy.origin);};
	qc::ad_MonsterFireGrenade(E(G->self)->origin, E(E(G->self)->enemy)->origin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:216
void ad_hogreham_shoot5 ()
{
	QCPP_ENTERF(16326, 2);
	// void() ad_hogreham_shoot5 =[ $shoot5,  ad_hogreham_shoot6 ] {ad_ai_face();};
	QCPP_STATE(85.0f, G->ad_hogreham_shoot6);
	QCPP_CALL(572416, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:217
void ad_hogreham_shoot6 ()
{
	QCPP_ENTERF(16327, 2);
	// void() ad_hogreham_shoot6 =[ $shoot6,  ad_hogreham_shoot7 ] {ad_ai_face();};
	QCPP_STATE(86.0f, G->ad_hogreham_shoot7);
	QCPP_CALL(572419, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:218
void ad_hogreham_shoot7 ()
{
	QCPP_ENTERF(16328, 2);
	// void() ad_hogreham_shoot7 =[ $shoot7,  ad_hogreham_run1 ] {ad_ai_face();};
	QCPP_STATE(87.0f, G->ad_hogreham_run1);
	QCPP_CALL(572422, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:223
void ad_hogreham_painA1 ()
{
	QCPP_ENTERF(16329, 2);
	// void() ad_hogreham_painA1 =[ $painA1, ad_hogreham_painA2 ] {};
	QCPP_STATE(94.0f, G->ad_hogreham_painA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:224
void ad_hogreham_painA2 ()
{
	QCPP_ENTERF(16330, 2);
	// void() ad_hogreham_painA2 =[ $painA2, ad_hogreham_painA3 ] {};
	QCPP_STATE(95.0f, G->ad_hogreham_painA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:225
void ad_hogreham_painA3 ()
{
	QCPP_ENTERF(16331, 2);
	// void() ad_hogreham_painA3 =[ $painA3, ad_hogreham_painA4 ] {};
	QCPP_STATE(96.0f, G->ad_hogreham_painA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:226
void ad_hogreham_painA4 ()
{
	QCPP_ENTERF(16332, 2);
	// void() ad_hogreham_painA4 =[ $painA4, ad_hogreham_painA5 ] {};
	QCPP_STATE(97.0f, G->ad_hogreham_painA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:227
void ad_hogreham_painA5 ()
{
	QCPP_ENTERF(16333, 2);
	// void() ad_hogreham_painA5 =[ $painA5, ad_hogreham_run1 ] {};
	QCPP_STATE(98.0f, G->ad_hogreham_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:232
void ad_hogreham_painB1 ()
{
	QCPP_ENTERF(16334, 3);
	// void() ad_hogreham_painB1 =[ $painB1, ad_hogreham_painB2 ] {ad_ai_pain(7);};
	QCPP_STATE(99.0f, G->ad_hogreham_painB2);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(572436, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:233
void ad_hogreham_painB2 ()
{
	QCPP_ENTERF(16335, 3);
	// void() ad_hogreham_painB2 =[ $painB2, ad_hogreham_painB3 ] {ad_ai_pain(5);};
	QCPP_STATE(100.0f, G->ad_hogreham_painB3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(572440, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:234
void ad_hogreham_painB3 ()
{
	QCPP_ENTERF(16336, 2);
	// void() ad_hogreham_painB3 =[ $painB3, ad_hogreham_painB4 ] {};
	QCPP_STATE(101.0f, G->ad_hogreham_painB4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:235
void ad_hogreham_painB4 ()
{
	QCPP_ENTERF(16337, 3);
	// void() ad_hogreham_painB4 =[ $painB4, ad_hogreham_painB5 ] {ad_monster_footstep(ad_FALSE); };
	QCPP_STATE(102.0f, G->ad_hogreham_painB5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572446, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:236
void ad_hogreham_painB5 ()
{
	QCPP_ENTERF(16338, 2);
	// void() ad_hogreham_painB5 =[ $painB5, ad_hogreham_painB6 ] {};
	QCPP_STATE(103.0f, G->ad_hogreham_painB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:237
void ad_hogreham_painB6 ()
{
	QCPP_ENTERF(16339, 3);
	// void() ad_hogreham_painB6 =[ $painB6, ad_hogreham_painB7 ] {ad_ai_forward(2);};
	QCPP_STATE(104.0f, G->ad_hogreham_painB7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572452, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:238
void ad_hogreham_painB7 ()
{
	QCPP_ENTERF(16340, 3);
	// void() ad_hogreham_painB7 =[ $painB7, ad_hogreham_painB8 ] {ad_ai_forward(2);};
	QCPP_STATE(105.0f, G->ad_hogreham_painB8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572456, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:239
void ad_hogreham_painB8 ()
{
	QCPP_ENTERF(16341, 3);
	// void() ad_hogreham_painB8 =[ $painB8, ad_hogreham_painB9 ] {ad_ai_forward(2);};
	QCPP_STATE(106.0f, G->ad_hogreham_painB9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572460, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:240
void ad_hogreham_painB9 ()
{
	QCPP_ENTERF(16342, 3);
	// void() ad_hogreham_painB9 =[ $painB9, ad_hogreham_painB10] {ad_ai_forward(2);};
	QCPP_STATE(107.0f, G->ad_hogreham_painB10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572464, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:241
void ad_hogreham_painB10 ()
{
	QCPP_ENTERF(16343, 3);
	// void() ad_hogreham_painB10=[ $painB10, ad_hogreham_painB11] {ad_ai_forward(2);};
	QCPP_STATE(108.0f, G->ad_hogreham_painB11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572468, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:242
void ad_hogreham_painB11 ()
{
	QCPP_ENTERF(16344, 3);
	// void() ad_hogreham_painB11=[ $painB11, ad_hogreham_painB12] {ad_ai_forward(2);};
	QCPP_STATE(109.0f, G->ad_hogreham_painB12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572472, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:243
void ad_hogreham_painB12 ()
{
	QCPP_ENTERF(16345, 3);
	// void() ad_hogreham_painB12=[ $painB12, ad_hogreham_painB13] {ad_ai_forward(2);};
	QCPP_STATE(110.0f, G->ad_hogreham_painB13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572476, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:244
void ad_hogreham_painB13 ()
{
	QCPP_ENTERF(16346, 3);
	// void() ad_hogreham_painB13=[ $painB13, ad_hogreham_run1 ] {ad_monster_footstep(ad_FALSE); ad_ai_forward(2);};
	QCPP_STATE(111.0f, G->ad_hogreham_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572480, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572482, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:249
void ad_hogreham_painC1 ()
{
	QCPP_ENTERF(16347, 3);
	// void() ad_hogreham_painC1 =[ $painC1, ad_hogreham_painC2 ] {ad_ai_pain(5);};
	QCPP_STATE(112.0f, G->ad_hogreham_painC2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(572486, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:250
void ad_hogreham_painC2 ()
{
	QCPP_ENTERF(16348, 3);
	// void() ad_hogreham_painC2 =[ $painC2, ad_hogreham_painC3 ] {ad_ai_pain(2);};
	QCPP_STATE(113.0f, G->ad_hogreham_painC3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(572490, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:251
void ad_hogreham_painC3 ()
{
	QCPP_ENTERF(16349, 2);
	// void() ad_hogreham_painC3 =[ $painC3, ad_hogreham_painC4 ] {};
	QCPP_STATE(114.0f, G->ad_hogreham_painC4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:252
void ad_hogreham_painC4 ()
{
	QCPP_ENTERF(16350, 2);
	// void() ad_hogreham_painC4 =[ $painC4, ad_hogreham_painC5 ] {};
	QCPP_STATE(115.0f, G->ad_hogreham_painC5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:253
void ad_hogreham_painC5 ()
{
	QCPP_ENTERF(16351, 3);
	// void() ad_hogreham_painC5 =[ $painC5, ad_hogreham_painC6 ] {ad_hogreham_sound(3);}; // Ogre hits floor
	QCPP_STATE(116.0f, G->ad_hogreham_painC6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572498, 1, qct::ad_hogreham_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:254
void ad_hogreham_painC6 ()
{
	QCPP_ENTERF(16352, 2);
	// void() ad_hogreham_painC6 =[ $painC6, ad_hogreham_painC7 ] {};
	QCPP_STATE(117.0f, G->ad_hogreham_painC7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:255
void ad_hogreham_painC7 ()
{
	QCPP_ENTERF(16353, 2);
	// void() ad_hogreham_painC7 =[ $painC7, ad_hogreham_painC8 ] {};
	QCPP_STATE(118.0f, G->ad_hogreham_painC8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:256
void ad_hogreham_painC8 ()
{
	QCPP_ENTERF(16354, 2);
	// void() ad_hogreham_painC8 =[ $painC8, ad_hogreham_painC9 ] {};
	QCPP_STATE(119.0f, G->ad_hogreham_painC9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:257
void ad_hogreham_painC9 ()
{
	QCPP_ENTERF(16355, 2);
	// void() ad_hogreham_painC9 =[ $painC9, ad_hogreham_painC10 ] {};
	QCPP_STATE(120.0f, G->ad_hogreham_painC10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:258
void ad_hogreham_painC10 ()
{
	QCPP_ENTERF(16356, 3);
	// void() ad_hogreham_painC10=[ $painC10, ad_hogreham_painC11 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(121.0f, G->ad_hogreham_painC11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572510, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:259
void ad_hogreham_painC11 ()
{
	QCPP_ENTERF(16357, 2);
	// void() ad_hogreham_painC11=[ $painC11, ad_hogreham_painC12 ] {};
	QCPP_STATE(122.0f, G->ad_hogreham_painC12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:260
void ad_hogreham_painC12 ()
{
	QCPP_ENTERF(16358, 2);
	// void() ad_hogreham_painC12=[ $painC12, ad_hogreham_painC13 ] {};
	QCPP_STATE(123.0f, G->ad_hogreham_painC13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:261
void ad_hogreham_painC13 ()
{
	QCPP_ENTERF(16359, 3);
	// void() ad_hogreham_painC13=[ $painC13, ad_hogreham_painC14 ] {ad_monster_footstep(ad_FALSE);ad_ai_forward(3);};
	QCPP_STATE(124.0f, G->ad_hogreham_painC14);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572518, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572520, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:262
void ad_hogreham_painC14 ()
{
	QCPP_ENTERF(16360, 3);
	// void() ad_hogreham_painC14=[ $painC14, ad_hogreham_painC15 ] {ad_ai_forward(4);};
	QCPP_STATE(125.0f, G->ad_hogreham_painC15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572524, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:263
void ad_hogreham_painC15 ()
{
	QCPP_ENTERF(16361, 3);
	// void() ad_hogreham_painC15=[ $painC15, ad_hogreham_painC16 ] {ad_ai_forward(4);};
	QCPP_STATE(126.0f, G->ad_hogreham_painC16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572528, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:264
void ad_hogreham_painC16 ()
{
	QCPP_ENTERF(16362, 3);
	// void() ad_hogreham_painC16=[ $painC16, ad_hogreham_painC17 ] {ad_ai_forward(5);};
	QCPP_STATE(127.0f, G->ad_hogreham_painC17);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(572532, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:265
void ad_hogreham_painC17 ()
{
	QCPP_ENTERF(16363, 3);
	// void() ad_hogreham_painC17=[ $painC17, ad_hogreham_run1 ] {ad_ai_forward(4);};
	QCPP_STATE(128.0f, G->ad_hogreham_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572536, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:269
void ad_hogreham_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(16364, 3);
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
			// self.lip = random();
			F(OFS_RETURN) = qbi::random();
			QSETF(G->self, fld::lip, 572554, F(OFS_RETURN));
			// if (self.lip < 0.65) ad_hogreham_painA1 ();
			if (E(G->self)->lip < 0.649999976f)
			{
				qc::ad_hogreham_painA1();
				// else if (self.lip < 0.85) {
			}
			else if (E(G->self)->lip < 0.850000024f)
			{
				// self.ad_pain_finished = time + 2;
				QSETF(G->self, fld::ad_pain_finished, 572565, G->time + 2.0f);
				// ad_hogreham_painB1 ();
				qc::ad_hogreham_painB1();
				// else {
				// self.ad_pain_finished = time + 2;
			}
			else
			{
				QSETF(G->self, fld::ad_pain_finished, 572570, G->time + 2.0f);
				// ad_hogreham_painC1 ();
				qc::ad_hogreham_painC1();
				// if (self.ad_pain_check == 2) {
			}
		}
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 572576, 0.0f);
			// if (random() < 0.5) {
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// self.ad_pain_finished = time + 1.3;
				QSETF(G->self, fld::ad_pain_finished, 572582, G->time + 1.29999995f);
				// ad_hogre_painC1 (); // Fall to ground
				qc::ad_hogre_painC1();
				// };
				QCPP_LEAVE(); return;
			}
			// self.ad_pain_finished = time + 1.7;
			QSETF(G->self, fld::ad_pain_finished, 572587, G->time + 1.70000005f);
			// ad_hogre_painB1 (); // Stagger backwards
			qc::ad_hogre_painB1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:308
void ad_hogreham_dieA1 ()
{
	QCPP_ENTERF(16365, 3);
	// void() ad_hogreham_dieA1 =[ $deathA1, ad_hogreham_dieA2 ] {ad_ai_forward(14);};
	QCPP_STATE(137.0f, G->ad_hogreham_dieA2);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(572593, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:309
void ad_hogreham_dieA2 ()
{
	QCPP_ENTERF(16366, 2);
	// void() ad_hogreham_dieA2 =[ $deathA2, ad_hogreham_dieA3 ] {ad_monster_check_gib();ad_ai_forward(14);};
	QCPP_STATE(138.0f, G->ad_hogreham_dieA3);
	QCPP_CALL(572596, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(572598, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:310
void ad_hogreham_dieA3 ()
{
	QCPP_ENTERF(16367, 2);
	// void() ad_hogreham_dieA3 =[ $deathA3, ad_hogreham_dieA4 ] {ad_monster_check_gib();ad_ai_forward(3);
	QCPP_STATE(139.0f, G->ad_hogreham_dieA4);
	qc::ad_monster_check_gib();
	qc::ad_ai_forward(3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	QSETF(G->self, fld::solid, 572604, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:312
void ad_hogreham_dieA4 ()
{
	QCPP_ENTERF(16368, 3);
	// void() ad_hogreham_dieA4 =[ $deathA4, ad_hogreham_dieA5 ] {ad_ai_forward(1);};
	QCPP_STATE(140.0f, G->ad_hogreham_dieA5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(572612, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:313
void ad_hogreham_dieA5 ()
{
	QCPP_ENTERF(16369, 3);
	// void() ad_hogreham_dieA5 =[ $deathA5, ad_hogreham_dieA6 ] {ad_ai_forward(1);};
	QCPP_STATE(141.0f, G->ad_hogreham_dieA6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(572616, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:314
void ad_hogreham_dieA6 ()
{
	QCPP_ENTERF(16370, 3);
	// void() ad_hogreham_dieA6 =[ $deathA6, ad_hogreham_dieA7 ] {ad_ai_forward(1);};
	QCPP_STATE(142.0f, G->ad_hogreham_dieA7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(572620, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:315
void ad_hogreham_dieA7 ()
{
	QCPP_ENTERF(16371, 3);
	// void() ad_hogreham_dieA7 =[ $deathA7, ad_hogreham_dieA8 ] {ad_hogreham_sound(3);}; // Hammer hits floor
	QCPP_STATE(143.0f, G->ad_hogreham_dieA8);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572624, 1, qct::ad_hogreham_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:316
void ad_hogreham_dieA8 ()
{
	QCPP_ENTERF(16372, 2);
	// void() ad_hogreham_dieA8 =[ $deathA8, ad_hogreham_dieA9 ] {};
	QCPP_STATE(144.0f, G->ad_hogreham_dieA9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:317
void ad_hogreham_dieA9 ()
{
	QCPP_ENTERF(16373, 2);
	// void() ad_hogreham_dieA9 =[ $deathA9, ad_hogreham_dieA10 ] {ad_monster_death_postcheck();};
	QCPP_STATE(145.0f, G->ad_hogreham_dieA10);
	QCPP_CALL(572629, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:318
void ad_hogreham_dieA10 ()
{
	QCPP_ENTERF(16374, 2);
	// void() ad_hogreham_dieA10 =[ $deathA10, ad_hogreham_dieA10 ] {ad_monster_deadbody_check();};
	QCPP_STATE(146.0f, G->ad_hogreham_dieA10);
	QCPP_CALL(572632, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:321
void ad_hogreham_dieB1 ()
{
	QCPP_ENTERF(16375, 3);
	// void() ad_hogreham_dieB1 =[ $deathB1, ad_hogreham_dieB2 ] {ad_ai_back(4);};
	QCPP_STATE(147.0f, G->ad_hogreham_dieB2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572636, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:322
void ad_hogreham_dieB2 ()
{
	QCPP_ENTERF(16376, 2);
	// void() ad_hogreham_dieB2 =[ $deathB2, ad_hogreham_dieB3 ] {ad_monster_check_gib();ad_ai_back(10);};
	QCPP_STATE(148.0f, G->ad_hogreham_dieB3);
	QCPP_CALL(572639, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(572641, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:323
void ad_hogreham_dieB3 ()
{
	QCPP_ENTERF(16377, 2);
	// void() ad_hogreham_dieB3 =[ $deathB3, ad_hogreham_dieB4 ] {ad_monster_check_gib();ad_ai_back(3);};
	QCPP_STATE(149.0f, G->ad_hogreham_dieB4);
	QCPP_CALL(572644, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572646, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:324
void ad_hogreham_dieB4 ()
{
	QCPP_ENTERF(16378, 3);
	// void() ad_hogreham_dieB4 =[ $deathB4, ad_hogreham_dieB5 ] {ad_ai_back(1);
	QCPP_STATE(150.0f, G->ad_hogreham_dieB5);
	qc::ad_ai_back(1.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	QSETF(G->self, fld::solid, 572651, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:326
void ad_hogreham_dieB5 ()
{
	QCPP_ENTERF(16379, 2);
	// void() ad_hogreham_dieB5 =[ $deathB5, ad_hogreham_dieB6 ] {};
	QCPP_STATE(151.0f, G->ad_hogreham_dieB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:327
void ad_hogreham_dieB6 ()
{
	QCPP_ENTERF(16380, 2);
	// void() ad_hogreham_dieB6 =[ $deathB6, ad_hogreham_dieB7 ] {};
	QCPP_STATE(152.0f, G->ad_hogreham_dieB7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:328
void ad_hogreham_dieB7 ()
{
	QCPP_ENTERF(16381, 3);
	// void() ad_hogreham_dieB7 =[ $deathB7, ad_hogreham_dieB8 ] {ad_ai_back(1);};
	QCPP_STATE(153.0f, G->ad_hogreham_dieB8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(572663, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:329
void ad_hogreham_dieB8 ()
{
	QCPP_ENTERF(16382, 3);
	// void() ad_hogreham_dieB8 =[ $deathB8, ad_hogreham_dieB9 ] {ad_ai_back(1);};
	QCPP_STATE(154.0f, G->ad_hogreham_dieB9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(572667, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:330
void ad_hogreham_dieB9 ()
{
	QCPP_ENTERF(16383, 3);
	// void() ad_hogreham_dieB9 =[ $deathB9, ad_hogreham_dieB10 ] {ad_hogreham_sound(3);}; // Hammer hits floor
	QCPP_STATE(155.0f, G->ad_hogreham_dieB10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(572671, 1, qct::ad_hogreham_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:331
void ad_hogreham_dieB10 ()
{
	QCPP_ENTERF(16384, 2);
	// void() ad_hogreham_dieB10 =[ $deathB10, ad_hogreham_dieB11 ] {};
	QCPP_STATE(156.0f, G->ad_hogreham_dieB11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:332
void ad_hogreham_dieB11 ()
{
	QCPP_ENTERF(16385, 2);
	// void() ad_hogreham_dieB11 =[ $deathB11, ad_hogreham_dieB12 ] {};
	QCPP_STATE(157.0f, G->ad_hogreham_dieB12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:333
void ad_hogreham_dieB12 ()
{
	QCPP_ENTERF(16386, 2);
	// void() ad_hogreham_dieB12 =[ $deathB12, ad_hogreham_dieB13 ] {};
	QCPP_STATE(158.0f, G->ad_hogreham_dieB13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:334
void ad_hogreham_dieB13 ()
{
	QCPP_ENTERF(16387, 2);
	// void() ad_hogreham_dieB13 =[ $deathB13, ad_hogreham_dieB14 ] {ad_monster_death_postcheck();};
	QCPP_STATE(159.0f, G->ad_hogreham_dieB14);
	QCPP_CALL(572680, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:335
void ad_hogreham_dieB14 ()
{
	QCPP_ENTERF(16388, 2);
	// void() ad_hogreham_dieB14 =[ $deathB14, ad_hogreham_dieB14 ] {ad_monster_deadbody_check();};
	QCPP_STATE(160.0f, G->ad_hogreham_dieB14);
	QCPP_CALL(572683, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:338
void ad_hogreham_die ()
{
	QCPP_ENTERF(16389, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// self.lip = random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::lip, 572695, F(OFS_RETURN));
		// if (self.lip < 0.5) ad_hogreham_dieA1();
		if (E(G->self)->lip < 0.5f)
		{
			qc::ad_hogreham_dieA1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_hogreham_dieB1();
		qc::ad_hogreham_dieB1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:352
void ad_hogreham_sound (float ad_soundtype)
{
	QCPP_ENTERF(16390, 2);
	// if (ad_soundtype == 1) sound (self, ad_CHAN_VOICE, "ogre/ogdrag.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 1.0f)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53625, "ogre/ogdrag.wav"), 1.0f, G->VR_ATT_DAGGER_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_soundtype == 2) sound (self, ad_CHAN_WEAPON, "ogre/ogsawatk.wav", 1, ad_ATTN_NORM);
	if (ad_soundtype == 2.0f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(55581, "ogre/ogsawatk.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_soundtype == 3) sound (self, ad_CHAN_WEAPON, ad_GIB_SOUND_WOOD, 1, ad_ATTN_NORM);
	if (ad_soundtype == 3.0f)
	{
		qc::sound(G->self, G->TRUE_, G->ad_GIB_SOUND_WOOD, 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else if (ad_soundtype == 4) sound (self, ad_CHAN_VOICE, "ogre/ham_swipe.wav", 1, ad_ATTN_IDLE);
	if (ad_soundtype == 4.0f)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69226, "ogre/ham_swipe.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:364
void ad_hogreham_wakeup1a ()
{
	QCPP_ENTERF(16391, 2);
	// void() ad_hogreham_wakeup1a =[ $smash7,  ad_hogreham_wakeup2a ] {ad_monster_sightsound();};
	QCPP_STATE(48.0f, G->ad_hogreham_wakeup2a);
	QCPP_CALL(572741, 0, qct::ad_monster_sightsound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:365
void ad_hogreham_wakeup2a ()
{
	QCPP_ENTERF(16392, 2);
	// void() ad_hogreham_wakeup2a =[ $smash6,  ad_hogreham_wakeup3a ] {};
	QCPP_STATE(47.0f, G->ad_hogreham_wakeup3a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:366
void ad_hogreham_wakeup3a ()
{
	QCPP_ENTERF(16393, 2);
	// void() ad_hogreham_wakeup3a =[ $smash8,  ad_hogreham_wakeup4a ] {};
	QCPP_STATE(49.0f, G->ad_hogreham_wakeup4a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:367
void ad_hogreham_wakeup4a ()
{
	QCPP_ENTERF(16394, 2);
	// void() ad_hogreham_wakeup4a =[ $smash9,  ad_hogreham_wakeup5a ] {};
	QCPP_STATE(50.0f, G->ad_hogreham_wakeup5a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:368
void ad_hogreham_wakeup5a ()
{
	QCPP_ENTERF(16395, 2);
	// void() ad_hogreham_wakeup5a =[ $smash10,  ad_hogreham_wakeup6a ] {};
	QCPP_STATE(51.0f, G->ad_hogreham_wakeup6a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:369
void ad_hogreham_wakeup6a ()
{
	QCPP_ENTERF(16396, 2);
	// void() ad_hogreham_wakeup6a =[ $smash11,  ad_hogreham_wakeup7a ] {};
	QCPP_STATE(52.0f, G->ad_hogreham_wakeup7a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:370
void ad_hogreham_wakeup7a ()
{
	QCPP_ENTERF(16397, 2);
	// void() ad_hogreham_wakeup7a =[ $smash12,  ad_hogreham_wakeup8a ] {};
	QCPP_STATE(53.0f, G->ad_hogreham_wakeup8a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:371
void ad_hogreham_wakeup8a ()
{
	QCPP_ENTERF(16398, 2);
	// void() ad_hogreham_wakeup8a =[ $smash13,  ad_hogreham_wakeup9a ] {};
	QCPP_STATE(54.0f, G->ad_hogreham_wakeup9a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:372
void ad_hogreham_wakeup9a ()
{
	QCPP_ENTERF(16399, 2);
	// void() ad_hogreham_wakeup9a =[ $smash14,  ad_hogreham_run1 ] {};
	QCPP_STATE(55.0f, G->ad_hogreham_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogreham.qc:385
void ad_monster_hogreham ()
{
	QCPP_ENTERF(16400, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_hogreham.mdl";  // New Ogre Model
	QSETI(G->self, fld::mdl, 572763, QSTR(69227, "progs/mon_hogreham.mdl"));
	// self.ad_headmdl = "progs/h_hogreham.mdl";  // Large head
	QSETI(G->self, fld::ad_headmdl, 572765, QSTR(69228, "progs/h_hogreham.mdl"));
	// self.ad_gib1mdl = "progs/w_ogreham.mdl";  // Ogre Hammer (3 skins)
	QSETI(G->self, fld::ad_gib1mdl, 572767, QSTR(69229, "progs/w_ogreham.mdl"));
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl";  // Left foot
	QSETI(G->self, fld::ad_gib2mdl, 572769, QSTR(68742, "progs/gib_ogfoot1.mdl"));
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl";  // Right foot
	QSETI(G->self, fld::ad_gib3mdl, 572771, QSTR(68743, "progs/gib_ogfoot2.mdl"));
	// self.ad_gib4mdl = "progs/w_ogregl.mdl";  // Grenade Launcher
	QSETI(G->self, fld::ad_gib4mdl, 572773, QSTR(68744, "progs/w_ogregl.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_GRENADE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADE);
	// precache_model (ad_MODEL_PROJ_RINGSHOCK);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_RINGSHOCK);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// precache_model (self.ad_gib4mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib4mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	QSETF(G->self, fld::ad_gib1sound, 572791, G->VR_MELEE_JUMP_);
	// self.ad_idle_sound = "ogre/ogidle.wav";
	QSETI(G->self, fld::ad_idle_sound, 572793, QSTR(55578, "ogre/ogidle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_idle_soundcom = "ogre/ogidle2.wav";
	QSETI(G->self, fld::ad_idle_soundcom, 572797, QSTR(55579, "ogre/ogidle2.wav"));
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_soundcom));
	// precache_sound ("ogre/ogdrag.wav");  // Chainsaw scrap on floor sound
	QBUILTIN(qb::precache_sound, QSTR(53625, "ogre/ogdrag.wav"));
	// self.ad_death_sound = "ogre/ogdth.wav";
	QSETI(G->self, fld::ad_death_sound, 572803, QSTR(55577, "ogre/ogdth.wav"));
	// precache_sound (self.ad_death_sound);  // Death sound
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// self.ad_pain_sound = "ogre/ogpain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 572807, QSTR(55580, "ogre/ogpain1.wav"));
	// precache_sound (self.ad_pain_sound);  // Pain
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound ("ogre/ogsawatk.wav"); // Attack
	QBUILTIN(qb::precache_sound, QSTR(55581, "ogre/ogsawatk.wav"));
	// precache_sound ("ogre/ham_swipe.wav"); // hammer swipe
	QBUILTIN(qb::precache_sound, QSTR(69226, "ogre/ham_swipe.wav"));
	// precache_sound ("ogre/ham_hit.wav"); // hammer hit ground
	QBUILTIN(qb::precache_sound, QSTR(69224, "ogre/ham_hit.wav"));
	// precache_sound ("ogre/ham_wave.wav"); // hammer shockwave
	QBUILTIN(qb::precache_sound, QSTR(69225, "ogre/ham_wave.wav"));
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	QSETI(G->self, fld::ad_meleehitsound, 572819, G->ad_GIB_SOUND_HEAVY);
	// precache_sound (self.ad_meleehitsound); // hammer hit
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_meleehitsound));
	// self.ad_sight_sound = "ogre/ogwake.wav";
	QSETI(G->self, fld::ad_sight_sound, 572823, QSTR(53628, "ogre/ogwake.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 572827, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 572829, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 572834, G->AID_PLASMA_);
	}
	// if (self.health < 1) self.health = 300;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 572839, 300.0f);
	}
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_HOGRE_METUPG;
		QSETF(G->self, fld::health, 572847, E(G->self)->health + G->MG3_BASE_HEALTH_);
		// self.ad_gib1skin = 1;
		QSETF(G->self, fld::ad_gib1skin, 572849, 1.0f);
		// self.skin = 1;
		QSETF(G->self, fld::skin, 572851, 1.0f);
		// else {
		// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	}
	else
	{
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			QSETI(G->self, fld::ad_gib1mdl, 572858, E(G->self)->ad_gib4mdl);
		}
		// self.ad_gib4mdl = "";
	}
	QSETI(G->self, fld::ad_gib4mdl, 572860, QSTR(53425, ""));
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 572866, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADEGRN);
	}
	// self.ad_gibhealth = -80;
	QSETF(G->self, fld::ad_gibhealth, 572870, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 572872, 0.0f);
	// self.ad_pain_flinch = 100;
	QSETF(G->self, fld::ad_pain_flinch, 572874, 100.0f);
	// self.ad_pain_timeout = 2;  // High pain resistance
	QSETF(G->self, fld::ad_pain_timeout, 572876, 2.0f);
	// self.ad_pain_longanim = ad_FALSE;
	QSETF(G->self, fld::ad_pain_longanim, 572878, 0.0f);
	// self.ad_steptype = ad_FS_TYPEHEAVY;
	QSETF(G->self, fld::ad_steptype, 572880, G->AID_LAVA_NAILS_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	QSETF(G->self, fld::ad_attack_explosive, 572882, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;    // Smash contact
	QSETF(G->self, fld::ad_meleecontact, 572884, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEBLUNTOGRE; // Hammer range
	QSETF(G->self, fld::ad_meleerange, 572886, G->TOOCLOSE_CHARMER_DISTANCE_);
	// self.ad_movespeed = 0;      // Cannot be turret
	QSETF(G->self, fld::ad_movespeed, 572888, 0.0f);
	// self.ad_deathstring = " was pulverized by a Hammer Ogre\n";
	QSETI(G->self, fld::ad_deathstring, 572890, QSTR(69230, " was pulverized by a Hammer Ogre\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 572892, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 572894, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 572896, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 572898, 0.0f);
	// self.ad_th_checkattack = ad_OgreHamCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 572900, G->ad_OgreHamCheckAttack);
	// self.ad_th_stand = ad_hogreham_stand1;
	QSETI(G->self, fld::ad_th_stand, 572902, G->ad_hogreham_stand1);
	// self.ad_th_walk = ad_hogreham_walk1;
	QSETI(G->self, fld::ad_th_walk, 572904, G->ad_hogreham_walk1);
	// self.ad_th_run = ad_hogreham_run1;
	QSETI(G->self, fld::ad_th_run, 572906, G->ad_hogreham_run1);
	// self.ad_th_die = ad_hogreham_die;
	QSETI(G->self, fld::ad_th_die, 572908, G->ad_hogreham_die);
	// self.ad_th_melee = ad_hogreham_melee;
	QSETI(G->self, fld::ad_th_melee, 572910, G->ad_hogreham_melee);
	// self.ad_th_missile = ad_hogreham_shoot1;
	QSETI(G->self, fld::ad_th_missile, 572912, G->ad_hogreham_shoot1);
	// self.ad_th_pain = ad_hogreham_pain;
	QSETI(G->self, fld::ad_th_pain, 572914, G->ad_hogreham_pain);
	// self.ad_th_wakeup = ad_hogreham_wakeup1a;
	QSETI(G->self, fld::ad_th_wakeup, 572916, G->ad_hogreham_wakeup1a);
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (E(G->self)->ammo_rockets < 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 572921, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 4;
	}
	else if (E(G->self)->ammo_rockets == 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 572927, 4.0f);
	}
	// self.ad_classtype = ad_CT_MONHOGREHAM; // new style hunter ogre
	QSETF(G->self, fld::ad_classtype, 572929, G->ad_CT_MONHOGREHAM);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	QSETF(G->self, fld::ad_classgroup, 572931, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 572933, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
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
