// ad_mon_dguardquoth.cpp -- the game code of QuakeC's ad/ad_mon_dguardquoth.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_dguardquoth.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_client.h"
#include "decls/base.h"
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
constexpr int ad_attack_state = 3032;
constexpr int think = 44;
constexpr int effects = 32;
constexpr int ad_attack_speed = 3422;
constexpr int ad_attack_track = 3412;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int lip = 528;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib3mdl = 3783;
constexpr int ad_gib1sound = 3794;
constexpr int ad_idle_sound = 3507;
constexpr int ad_sight_count = 3516;
constexpr int ad_sight_sound = 3512;
constexpr int ad_sight_sound2 = 3513;
constexpr int ad_sight_sound3 = 3514;
constexpr int ad_sight_sound4 = 3515;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_death_sound = 3497;
constexpr int ad_death_sound2 = 3498;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_timeout = 3493;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int ad_attack_explosive = 3447;
constexpr int ad_attack_offset = 3428;
constexpr int ad_poisonous = 3098;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_charge = 3387;
constexpr int ad_th_missile = 3026;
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

// ad/ad_mon_dguardquoth.qc:85
void ad_dguardq_stand1 ()
{
	QCPP_ENTERF(14121, 2);
	// void() ad_dguardq_stand1 =[ $stand1, ad_dguardq_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_dguardq_stand2);
	QCPP_CALL(557499, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(557500, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:86
void ad_dguardq_stand2 ()
{
	QCPP_ENTERF(14122, 2);
	// void() ad_dguardq_stand2 =[ $stand2, ad_dguardq_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_dguardq_stand3);
	QCPP_CALL(557503, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:87
void ad_dguardq_stand3 ()
{
	QCPP_ENTERF(14123, 2);
	// void() ad_dguardq_stand3 =[ $stand3, ad_dguardq_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_dguardq_stand4);
	QCPP_CALL(557506, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:88
void ad_dguardq_stand4 ()
{
	QCPP_ENTERF(14124, 2);
	// void() ad_dguardq_stand4 =[ $stand4, ad_dguardq_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_dguardq_stand5);
	QCPP_CALL(557509, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:89
void ad_dguardq_stand5 ()
{
	QCPP_ENTERF(14125, 2);
	// void() ad_dguardq_stand5 =[ $stand5, ad_dguardq_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_dguardq_stand6);
	QCPP_CALL(557512, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:90
void ad_dguardq_stand6 ()
{
	QCPP_ENTERF(14126, 2);
	// void() ad_dguardq_stand6 =[ $stand6, ad_dguardq_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_dguardq_stand7);
	QCPP_CALL(557515, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:91
void ad_dguardq_stand7 ()
{
	QCPP_ENTERF(14127, 2);
	// void() ad_dguardq_stand7 =[ $stand7, ad_dguardq_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_dguardq_stand8);
	QCPP_CALL(557518, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:92
void ad_dguardq_stand8 ()
{
	QCPP_ENTERF(14128, 2);
	// void() ad_dguardq_stand8 =[ $stand8, ad_dguardq_stand9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_dguardq_stand9);
	QCPP_CALL(557521, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:93
void ad_dguardq_stand9 ()
{
	QCPP_ENTERF(14129, 2);
	// void() ad_dguardq_stand9 =[ $stand9, ad_dguardq_stand1 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_dguardq_stand1);
	QCPP_CALL(557524, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:96
void ad_dguardq_walk1 ()
{
	QCPP_ENTERF(14130, 2);
	// void() ad_dguardq_walk1 =[ $walk1,  ad_dguardq_walk2 ] {ad_monster_idle_sound(); ad_ai_walk(2);};
	QCPP_STATE(9.0f, G->ad_dguardq_walk2);
	QCPP_CALL(557527, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(557529, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:97
void ad_dguardq_walk2 ()
{
	QCPP_ENTERF(14131, 3);
	// void() ad_dguardq_walk2 =[ $walk2,  ad_dguardq_walk3 ] {ad_monster_footstep(ad_FALSE);ad_ai_walk(5);};
	QCPP_STATE(10.0f, G->ad_dguardq_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(557533, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(557535, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:98
void ad_dguardq_walk3 ()
{
	QCPP_ENTERF(14132, 3);
	// void() ad_dguardq_walk3 =[ $walk3,  ad_dguardq_walk4 ] {ad_ai_walk(5);};
	QCPP_STATE(11.0f, G->ad_dguardq_walk4);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(557539, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:99
void ad_dguardq_walk4 ()
{
	QCPP_ENTERF(14133, 3);
	// void() ad_dguardq_walk4 =[ $walk4,  ad_dguardq_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(12.0f, G->ad_dguardq_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(557543, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:100
void ad_dguardq_walk5 ()
{
	QCPP_ENTERF(14134, 3);
	// void() ad_dguardq_walk5 =[ $walk5,  ad_dguardq_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(13.0f, G->ad_dguardq_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(557547, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:101
void ad_dguardq_walk6 ()
{
	QCPP_ENTERF(14135, 3);
	// void() ad_dguardq_walk6 =[ $walk6,  ad_dguardq_walk7 ] {ad_ai_walk(2);};
	QCPP_STATE(14.0f, G->ad_dguardq_walk7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(557551, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:102
void ad_dguardq_walk7 ()
{
	QCPP_ENTERF(14136, 3);
	// void() ad_dguardq_walk7 =[ $walk7,  ad_dguardq_walk8 ] {ad_ai_walk(2);};
	QCPP_STATE(15.0f, G->ad_dguardq_walk8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(557555, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:103
void ad_dguardq_walk8 ()
{
	QCPP_ENTERF(14137, 3);
	// void() ad_dguardq_walk8 =[ $walk8,  ad_dguardq_walk9 ] {ad_ai_walk(3);};
	QCPP_STATE(16.0f, G->ad_dguardq_walk9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(557559, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:104
void ad_dguardq_walk9 ()
{
	QCPP_ENTERF(14138, 3);
	// void() ad_dguardq_walk9 =[ $walk9,  ad_dguardq_walk10 ] {ad_ai_walk(3);};
	QCPP_STATE(17.0f, G->ad_dguardq_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(557563, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:105
void ad_dguardq_walk10 ()
{
	QCPP_ENTERF(14139, 3);
	// void() ad_dguardq_walk10 =[ $walk10, ad_dguardq_walk11 ] {ad_ai_walk(4);};
	QCPP_STATE(18.0f, G->ad_dguardq_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(557567, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:106
void ad_dguardq_walk11 ()
{
	QCPP_ENTERF(14140, 3);
	// void() ad_dguardq_walk11 =[ $walk11, ad_dguardq_walk12 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(19.0f, G->ad_dguardq_walk12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(557571, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(557573, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:107
void ad_dguardq_walk12 ()
{
	QCPP_ENTERF(14141, 3);
	// void() ad_dguardq_walk12 =[ $walk12, ad_dguardq_walk13 ] {ad_ai_walk(4);};
	QCPP_STATE(20.0f, G->ad_dguardq_walk13);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(557577, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:108
void ad_dguardq_walk13 ()
{
	QCPP_ENTERF(14142, 3);
	// void() ad_dguardq_walk13 =[ $walk13, ad_dguardq_walk14 ] {ad_ai_walk(6);};
	QCPP_STATE(21.0f, G->ad_dguardq_walk14);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(557581, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:109
void ad_dguardq_walk14 ()
{
	QCPP_ENTERF(14143, 3);
	// void() ad_dguardq_walk14 =[ $walk14, ad_dguardq_walk15 ] {ad_ai_walk(2);};
	QCPP_STATE(22.0f, G->ad_dguardq_walk15);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(557585, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:110
void ad_dguardq_walk15 ()
{
	QCPP_ENTERF(14144, 3);
	// void() ad_dguardq_walk15 =[ $walk15, ad_dguardq_walk16 ] {ad_ai_walk(2);};
	QCPP_STATE(23.0f, G->ad_dguardq_walk16);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(557589, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:111
void ad_dguardq_walk16 ()
{
	QCPP_ENTERF(14145, 3);
	// void() ad_dguardq_walk16 =[ $walk16, ad_dguardq_walk17 ] {ad_ai_walk(4);};
	QCPP_STATE(24.0f, G->ad_dguardq_walk17);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(557593, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:112
void ad_dguardq_walk17 ()
{
	QCPP_ENTERF(14146, 3);
	// void() ad_dguardq_walk17 =[ $walk17, ad_dguardq_walk18 ] {ad_ai_walk(3);};
	QCPP_STATE(25.0f, G->ad_dguardq_walk18);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(557597, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:113
void ad_dguardq_walk18 ()
{
	QCPP_ENTERF(14147, 3);
	// void() ad_dguardq_walk18 =[ $walk18, ad_dguardq_walk19 ] {ad_ai_walk(3);};
	QCPP_STATE(26.0f, G->ad_dguardq_walk19);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(557601, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:114
void ad_dguardq_walk19 ()
{
	QCPP_ENTERF(14148, 3);
	// void() ad_dguardq_walk19 =[ $walk19, ad_dguardq_walk20 ] {ad_ai_walk(3);};
	QCPP_STATE(27.0f, G->ad_dguardq_walk20);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(557605, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:115
void ad_dguardq_walk20 ()
{
	QCPP_ENTERF(14149, 3);
	// void() ad_dguardq_walk20 =[ $walk20, ad_dguardq_walk1 ] {ad_ai_walk(2);};
	QCPP_STATE(28.0f, G->ad_dguardq_walk1);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(557609, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:118
void ad_dguardq_run1 ()
{
	QCPP_ENTERF(14150, 2);
	// void() ad_dguardq_run1 =[ $run1, ad_dguardq_run2 ] {ad_monster_idle_sound();ad_ai_run(20);};
	QCPP_STATE(29.0f, G->ad_dguardq_run2);
	QCPP_CALL(557612, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(557614, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:119
void ad_dguardq_run2 ()
{
	QCPP_ENTERF(14151, 3);
	// void() ad_dguardq_run2 =[ $run2, ad_dguardq_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	QCPP_STATE(30.0f, G->ad_dguardq_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(557618, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(557620, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:120
void ad_dguardq_run3 ()
{
	QCPP_ENTERF(14152, 3);
	// void() ad_dguardq_run3 =[ $run3, ad_dguardq_run4 ] {ad_ai_run(18);};
	QCPP_STATE(31.0f, G->ad_dguardq_run4);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(557624, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:121
void ad_dguardq_run4 ()
{
	QCPP_ENTERF(14153, 3);
	// void() ad_dguardq_run4 =[ $run4, ad_dguardq_run5 ] {ad_ai_run(16);};
	QCPP_STATE(32.0f, G->ad_dguardq_run5);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(557628, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:122
void ad_dguardq_run5 ()
{
	QCPP_ENTERF(14154, 3);
	// void() ad_dguardq_run5 =[ $run5, ad_dguardq_run6 ] {ad_ai_run(14);};
	QCPP_STATE(33.0f, G->ad_dguardq_run6);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(557632, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:123
void ad_dguardq_run6 ()
{
	QCPP_ENTERF(14155, 3);
	// void() ad_dguardq_run6 =[ $run6, ad_dguardq_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(25);};
	QCPP_STATE(34.0f, G->ad_dguardq_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(557636, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 25.0f;
	QCPP_CALL(557638, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:124
void ad_dguardq_run7 ()
{
	QCPP_ENTERF(14156, 3);
	// void() ad_dguardq_run7 =[ $run7, ad_dguardq_run8 ] {ad_ai_run(21);};
	QCPP_STATE(35.0f, G->ad_dguardq_run8);
	F(OFS_PARM0) = 21.0f;
	QCPP_CALL(557642, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:125
void ad_dguardq_run8 ()
{
	QCPP_ENTERF(14157, 3);
	// void() ad_dguardq_run8 =[ $run8, ad_dguardq_run1 ] {ad_ai_run(13);};
	QCPP_STATE(36.0f, G->ad_dguardq_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(557646, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:130
void ad_dguardq_smashforward ()
{
	QCPP_ENTERF(14158, 1);
	// void() ad_dguardq_smashforward = { ad_ai_face(); ad_ai_forward(1); };
	QCPP_CALL(557648, 0, qct::ad_ai_face);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(557650, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:134
void ad_dguardq_meleesmash ()
{
	QCPP_ENTERF(14159, 3);
	float ad_melee_dmg, t0;
	// ad_melee_dmg = 30;
	ad_melee_dmg = 30.0f;
	// ad_ai_damagebreakable(ad_melee_dmg * 3);
	qc::ad_ai_damagebreakable(ad_melee_dmg * 3.0f);
	// if (VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEDGUARDQ,ad_FALSE), ad_FALSE, ad_FALSE) && ad_CanDamage (self.enemy, self)) { // AD support: reach and melee arc 
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_SHOVE_MINSPEED_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(557661, 3, qct::VR_MeleeBlow);
	t0 = F(OFS_RETURN);
	if (t0 != 0.0f)
	{
		F(OFS_RETURN) = qc::ad_CanDamage(QI(QF(E(G->self)->enemy)), G->self);
	}
	if (t0 && F(OFS_RETURN))
	{
		// if (self.enemy.health < ad_melee_dmg) ad_melee_dmg = ad_melee_dmg * 3;
		if (E(E(G->self)->enemy)->health < ad_melee_dmg)
		{
			ad_melee_dmg = ad_melee_dmg * 3.0f;
		}
		// ad_T_Damage (self.enemy, self, self, ad_melee_dmg, ad_DAMARMOR);
		qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_melee_dmg, G->TRUE_);
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = qc::ad_crandom() * 100.0f;
		qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), t0);
		// ad_SpawnMeatSpray (self, self.enemy, ad_crandom() * 100);
		t0 = qc::ad_crandom() * 100.0f;
		qc::ad_SpawnMeatSpray(G->self, QI(QF(E(G->self)->enemy)), t0);
		// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
		if (E(G->self)->ad_poisonous != 0.0f)
		{
			qc::ad_PoisonDeBuff(QI(QF(E(G->self)->enemy)));
		}
		// sound(self, ad_CHAN_WEAPON, "dguard/slhit.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(68955, "dguard/slhit.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// sound(self, ad_CHAN_WEAPON, "dguard/slmiss1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->TRUE_, QSTR(68956, "dguard/slmiss1.wav"), 1.0f, G->TRUE_);
		// };
		QCPP_LEAVE(); return;
	}
	// else sound(self, ad_CHAN_WEAPON, "dguard/slmiss2.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68957, "dguard/slmiss2.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:166
void ad_dguardq_smash1 ()
{
	QCPP_ENTERF(14160, 9);
	// void() ad_dguardq_smash1 =[ $magica1, ad_dguardq_smash2 ] {
	QCPP_STATE(79.0f, G->ad_dguardq_smash2);
	// self.ad_attack_state = ad_AS_STRAIGHT;
	QSETF(G->self, fld::ad_attack_state, 557723, G->TRUE_);
	// sound(self, ad_CHAN_VOICE, "dguard/slash.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(68958, "dguard/slash.wav"), 1.0f, G->TRUE_);
	// ad_dguardq_smashforward();
	qc::ad_dguardq_smashforward();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:172
void ad_dguardq_smash2 ()
{
	QCPP_ENTERF(14161, 2);
	// void() ad_dguardq_smash2 =[ $magica2, ad_dguardq_smash3 ] {ad_dguardq_smashforward();};
	QCPP_STATE(80.0f, G->ad_dguardq_smash3);
	QCPP_CALL(557734, 0, qct::ad_dguardq_smashforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:173
void ad_dguardq_smash3 ()
{
	QCPP_ENTERF(14162, 2);
	// void() ad_dguardq_smash3 =[ $magica3, ad_dguardq_smash4 ] {ad_dguardq_smashforward();};
	QCPP_STATE(81.0f, G->ad_dguardq_smash4);
	QCPP_CALL(557737, 0, qct::ad_dguardq_smashforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:174
void ad_dguardq_smash4 ()
{
	QCPP_ENTERF(14163, 2);
	// void() ad_dguardq_smash4 =[ $magica4, ad_dguardq_smash5 ] {ad_dguardq_smashforward();};
	QCPP_STATE(82.0f, G->ad_dguardq_smash5);
	QCPP_CALL(557740, 0, qct::ad_dguardq_smashforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:175
void ad_dguardq_smash5 ()
{
	QCPP_ENTERF(14164, 2);
	// void() ad_dguardq_smash5 =[ $magica5, ad_dguardq_smash6 ] {ad_dguardq_smashforward();};
	QCPP_STATE(83.0f, G->ad_dguardq_smash6);
	QCPP_CALL(557743, 0, qct::ad_dguardq_smashforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:176
void ad_dguardq_smash6 ()
{
	QCPP_ENTERF(14165, 2);
	// void() ad_dguardq_smash6 =[ $magica6, ad_dguardq_smash7 ] {ad_dguardq_smashforward();};
	QCPP_STATE(84.0f, G->ad_dguardq_smash7);
	QCPP_CALL(557746, 0, qct::ad_dguardq_smashforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:177
void ad_dguardq_smash7 ()
{
	QCPP_ENTERF(14166, 2);
	// void() ad_dguardq_smash7 =[ $magica7, ad_dguardq_smash8 ] {ad_dguardq_smashforward();};
	QCPP_STATE(85.0f, G->ad_dguardq_smash8);
	QCPP_CALL(557749, 0, qct::ad_dguardq_smashforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:178
void ad_dguardq_smash8 ()
{
	QCPP_ENTERF(14167, 2);
	// void() ad_dguardq_smash8 =[ $magica8, ad_dguardq_smash9 ] {ad_dguardq_smashforward();};
	QCPP_STATE(86.0f, G->ad_dguardq_smash9);
	QCPP_CALL(557752, 0, qct::ad_dguardq_smashforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:179
void ad_dguardq_smash9 ()
{
	QCPP_ENTERF(14168, 2);
	// void() ad_dguardq_smash9 =[ $magica9, ad_dguardq_smash10 ] {ad_dguardq_smashforward();};
	QCPP_STATE(87.0f, G->ad_dguardq_smash10);
	QCPP_CALL(557755, 0, qct::ad_dguardq_smashforward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:180
void ad_dguardq_smash10 ()
{
	QCPP_ENTERF(14169, 2);
	// void() ad_dguardq_smash10 =[ $magica10, ad_dguardq_smash11 ] {
	QCPP_STATE(88.0f, G->ad_dguardq_smash11);
	// ad_dguardq_smashforward();
	QCPP_CALL(557758, 0, qct::ad_dguardq_smashforward);
	// ad_dguardq_meleesmash();
	QCPP_CALL(557759, 0, qct::ad_dguardq_meleesmash);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:184
void ad_dguardq_smash11 ()
{
	QCPP_ENTERF(14170, 2);
	// void() ad_dguardq_smash11 =[ $magica11, ad_dguardq_smash12 ] {};
	QCPP_STATE(89.0f, G->ad_dguardq_smash12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:185
void ad_dguardq_smash12 ()
{
	QCPP_ENTERF(14171, 2);
	// void() ad_dguardq_smash12 =[ $magica12, ad_dguardq_smash13 ] {};
	QCPP_STATE(90.0f, G->ad_dguardq_smash13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:186
void ad_dguardq_smash13 ()
{
	QCPP_ENTERF(14172, 2);
	// void() ad_dguardq_smash13 =[ $magica13, ad_dguardq_smash14 ] {};
	QCPP_STATE(91.0f, G->ad_dguardq_smash14);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:187
void ad_dguardq_smash14 ()
{
	QCPP_ENTERF(14173, 2);
	// void() ad_dguardq_smash14 =[ $magica14, ad_dguardq_run1 ] {ad_ai_face();};
	QCPP_STATE(92.0f, G->ad_dguardq_run1);
	QCPP_CALL(557768, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:192
void ad_dguardq_char_b1 ()
{
	QCPP_ENTERF(14174, 3);
	// void() ad_dguardq_char_b1 = [ $char_b1, ad_dguardq_char_b2 ] {ad_ai_charge(24); ad_ai_melee();};
	QCPP_STATE(106.0f, G->ad_dguardq_char_b2);
	F(OFS_PARM0) = 24.0f;
	QCPP_CALL(557772, 1, qct::ad_ai_charge);
	QCPP_CALL(557773, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:193
void ad_dguardq_char_b2 ()
{
	QCPP_ENTERF(14175, 2);
	// void() ad_dguardq_char_b2 = [ $char_b2, ad_dguardq_char_b3 ] {ad_dguardq_sword_sound(); ad_ai_charge(29); ad_ai_melee();};
	QCPP_STATE(107.0f, G->ad_dguardq_char_b3);
	QCPP_CALL(557776, 0, qct::ad_dguardq_sword_sound);
	F(OFS_PARM0) = 29.0f;
	QCPP_CALL(557778, 1, qct::ad_ai_charge);
	QCPP_CALL(557779, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:194
void ad_dguardq_char_b3 ()
{
	QCPP_ENTERF(14176, 3);
	// void() ad_dguardq_char_b3 = [ $char_b3, ad_dguardq_char_b4 ] {ad_ai_charge(22); ad_ai_melee();};
	QCPP_STATE(108.0f, G->ad_dguardq_char_b4);
	F(OFS_PARM0) = 22.0f;
	QCPP_CALL(557783, 1, qct::ad_ai_charge);
	QCPP_CALL(557784, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:195
void ad_dguardq_char_b4 ()
{
	QCPP_ENTERF(14177, 3);
	// void() ad_dguardq_char_b4 = [ $char_b4, ad_dguardq_char_b5 ] {ad_monster_footstep(ad_FALSE); ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(109.0f, G->ad_dguardq_char_b5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(557788, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(557790, 1, qct::ad_ai_charge);
	QCPP_CALL(557791, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:196
void ad_dguardq_char_b5 ()
{
	QCPP_ENTERF(14178, 3);
	// void() ad_dguardq_char_b5 = [ $char_b5, ad_dguardq_char_b6 ] {ad_ai_charge(18); ad_ai_melee();};
	QCPP_STATE(110.0f, G->ad_dguardq_char_b6);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(557795, 1, qct::ad_ai_charge);
	QCPP_CALL(557796, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:197
void ad_dguardq_char_b6 ()
{
	QCPP_ENTERF(14179, 3);
	// void() ad_dguardq_char_b6 = [ $char_b6, ad_dguardq_run1 ] {ad_ai_charge(20); ad_ai_melee();};
	QCPP_STATE(111.0f, G->ad_dguardq_run1);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(557800, 1, qct::ad_ai_charge);
	QCPP_CALL(557801, 0, qct::ad_ai_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:203
void ad_dguardq_fireball ()
{
	QCPP_ENTERF(14180, 3);
	float t0;
	glm::vec3 ad_org, ad_dir, ad_vec, v0;
	// if (VR_AimCone_Wait(ad_dguardq_fireball, VR_AIM_NARROW)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_dguardq_fireball, G->TRUE_) != 0.0f;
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
	// if ( !ad_visxray(ad_SUB_entEnemyTarget(), self.ad_attack_offset, '0 0 -16', ad_FALSE) ) {
	I(OFS_RETURN) = qc::ad_SUB_entEnemyTarget();
	t0 = qc::ad_visxray(QI(F(OFS_RETURN)), E(G->self)->ad_attack_offset, glm::vec3(0.0f, 0.0f, -16.0f), G->cVR_OffHand);
	if (!QI(t0))
	{
		// self.think = self.ad_th_run;
		QSETI(G->self, fld::think, 557825, E(G->self)->ad_th_run);
	}
	// self.effects = self.effects | ad_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 557829, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_dir = self.ad_attack_track - '0 0 16';
	ad_dir = E(G->self)->ad_attack_track - glm::vec3(0.0f, 0.0f, 16.0f);
	// ad_vec = normalize(ad_dir - ad_org);
	ad_vec = qbi::normalize(ad_dir - ad_org);
	// self.ad_attack_speed = ad_SPEED_DGQFB + (ad_skill * ad_SPEED_DGQFBSKILL);
	QSETF(G->self, fld::ad_attack_speed, 557844, G->ad_SPEED_DGQFB + (G->ad_skill * G->VR_SHOVE_MINSPEED_));
	// ad_Launch_Missile (ad_org, ad_vec, '0 0 0', ad_CT_PROJ_DGUARDQ, self.ad_attack_speed);
	qc::ad_Launch_Missile(ad_org, ad_vec, glm::vec3(0.0f, 0.0f, 0.0f), G->ad_CT_PROJ_DGUARDQ, E(G->self)->ad_attack_speed);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:231
void ad_dguardq_magicb1 ()
{
	QCPP_ENTERF(14181, 11);
	glm::vec3 v0;
	// void() ad_dguardq_magicb1 =[ $magicb1, ad_dguardq_magicb2 ] {
	QCPP_STATE(93.0f, G->ad_dguardq_magicb2);
	// self.ad_attack_track = self.enemy.origin;
	v0 = E(E(G->self)->enemy)->origin;
	QSETV3(G->self, fld::ad_attack_track, 557856, v0);
	// sound(self, ad_CHAN_WEAPON, "dguard/fire.wav", 1, ad_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(68959, "dguard/fire.wav"), 1.0f, G->TRUE_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:235
void ad_dguardq_magicb2 ()
{
	QCPP_ENTERF(14182, 2);
	// void() ad_dguardq_magicb2 =[ $magicb2, ad_dguardq_magicb3 ] {ad_ai_trackenemy();};
	QCPP_STATE(94.0f, G->ad_dguardq_magicb3);
	QCPP_CALL(557866, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:236
void ad_dguardq_magicb3 ()
{
	QCPP_ENTERF(14183, 2);
	// void() ad_dguardq_magicb3 =[ $magicb3, ad_dguardq_magicb4 ] {ad_ai_trackenemy();};
	QCPP_STATE(95.0f, G->ad_dguardq_magicb4);
	QCPP_CALL(557869, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:237
void ad_dguardq_magicb4 ()
{
	QCPP_ENTERF(14184, 2);
	// void() ad_dguardq_magicb4 =[ $magicb4, ad_dguardq_magicb5 ] {ad_ai_trackenemy();};
	QCPP_STATE(96.0f, G->ad_dguardq_magicb5);
	QCPP_CALL(557872, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:238
void ad_dguardq_magicb5 ()
{
	QCPP_ENTERF(14185, 2);
	// void() ad_dguardq_magicb5 =[ $magicb5, ad_dguardq_magicb6 ] {ad_ai_trackenemy();};
	QCPP_STATE(97.0f, G->ad_dguardq_magicb6);
	QCPP_CALL(557875, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:239
void ad_dguardq_magicb6 ()
{
	QCPP_ENTERF(14186, 2);
	// void() ad_dguardq_magicb6 =[ $magicb6, ad_dguardq_magicb7 ] {ad_ai_trackenemy();};
	QCPP_STATE(98.0f, G->ad_dguardq_magicb7);
	QCPP_CALL(557878, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:240
void ad_dguardq_magicb7 ()
{
	QCPP_ENTERF(14187, 2);
	// void() ad_dguardq_magicb7 =[ $magicb7, ad_dguardq_magicb8 ] {ad_ai_trackenemy();};
	QCPP_STATE(99.0f, G->ad_dguardq_magicb8);
	QCPP_CALL(557881, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:241
void ad_dguardq_magicb8 ()
{
	QCPP_ENTERF(14188, 2);
	// void() ad_dguardq_magicb8 =[ $magicb8, ad_dguardq_magicb9 ] {ad_ai_trackenemy();};
	QCPP_STATE(100.0f, G->ad_dguardq_magicb9);
	QCPP_CALL(557884, 0, qct::ad_ai_trackenemy);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:242
void ad_dguardq_magicb9 ()
{
	QCPP_ENTERF(14189, 2);
	// void() ad_dguardq_magicb9 =[ $magicb9, ad_dguardq_magicb10] {
	QCPP_STATE(101.0f, G->ad_dguardq_magicb10);
	// ad_ai_trackenemy();ad_dguardq_fireball();};
	QCPP_CALL(557887, 0, qct::ad_ai_trackenemy);
	QCPP_CALL(557888, 0, qct::ad_dguardq_fireball);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:244
void ad_dguardq_magicb10 ()
{
	QCPP_ENTERF(14190, 2);
	// void() ad_dguardq_magicb10 =[ $magicb10, ad_dguardq_magicb11] {};
	QCPP_STATE(102.0f, G->ad_dguardq_magicb11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:245
void ad_dguardq_magicb11 ()
{
	QCPP_ENTERF(14191, 2);
	// void() ad_dguardq_magicb11 =[ $magicb11, ad_dguardq_magicb12] {};
	QCPP_STATE(103.0f, G->ad_dguardq_magicb12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:246
void ad_dguardq_magicb12 ()
{
	QCPP_ENTERF(14192, 2);
	// void() ad_dguardq_magicb12 =[ $magicb12, ad_dguardq_magicb13] {};
	QCPP_STATE(104.0f, G->ad_dguardq_magicb13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:247
void ad_dguardq_magicb13 ()
{
	QCPP_ENTERF(14193, 2);
	// void() ad_dguardq_magicb13 =[ $magicb13, ad_dguardq_run1] {ad_ai_face();};
	QCPP_STATE(105.0f, G->ad_dguardq_run1);
	QCPP_CALL(557897, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:250
void ad_dguardq_pain1 ()
{
	QCPP_ENTERF(14194, 2);
	// void() ad_dguardq_pain1 =[ $pain1,  ad_dguardq_pain2 ] {};
	QCPP_STATE(37.0f, G->ad_dguardq_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:251
void ad_dguardq_pain2 ()
{
	QCPP_ENTERF(14195, 2);
	// void() ad_dguardq_pain2 =[ $pain2,  ad_dguardq_pain3 ] {};
	QCPP_STATE(38.0f, G->ad_dguardq_pain3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:252
void ad_dguardq_pain3 ()
{
	QCPP_ENTERF(14196, 2);
	// void() ad_dguardq_pain3 =[ $pain3,  ad_dguardq_pain4 ] {};
	QCPP_STATE(39.0f, G->ad_dguardq_pain4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:253
void ad_dguardq_pain4 ()
{
	QCPP_ENTERF(14197, 2);
	// void() ad_dguardq_pain4 =[ $pain4,  ad_dguardq_pain5 ] {};
	QCPP_STATE(40.0f, G->ad_dguardq_pain5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:254
void ad_dguardq_pain5 ()
{
	QCPP_ENTERF(14198, 2);
	// void() ad_dguardq_pain5 =[ $pain5,  ad_dguardq_run1 ] {};
	QCPP_STATE(41.0f, G->ad_dguardq_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:258
void ad_dguardq_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(14199, 3);
	float t0;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5)
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
			// if (self.ad_pain_check == 1) ad_dguardq_pain1 ();
		}
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			qc::ad_dguardq_pain1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.5;
			QSETF(G->self, fld::ad_pain_finished, 557940, G->time + 0.5f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 557942, 0.0f);
			// ad_dguardq_pain1 ();
			qc::ad_dguardq_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:278
void ad_dguardq_die1 ()
{
	QCPP_ENTERF(14200, 3);
	// void() ad_dguardq_die1 =[ $death1, ad_dguardq_die2 ] {ad_ai_forward(10);};
	QCPP_STATE(42.0f, G->ad_dguardq_die2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(557948, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:279
void ad_dguardq_die2 ()
{
	QCPP_ENTERF(14201, 2);
	// void() ad_dguardq_die2 =[ $death2, ad_dguardq_die3 ] {ad_monster_check_gib();ad_ai_forward(8);};
	QCPP_STATE(43.0f, G->ad_dguardq_die3);
	QCPP_CALL(557951, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(557953, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:280
void ad_dguardq_die3 ()
{
	QCPP_ENTERF(14202, 2);
	// void() ad_dguardq_die3 =[ $death3, ad_dguardq_die4 ] {ad_monster_check_gib();
	QCPP_STATE(44.0f, G->ad_dguardq_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT; ad_ai_forward(7);};
	QSETF(G->self, fld::solid, 557957, 0.0f);
	qc::ad_ai_forward(7.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:282
void ad_dguardq_die4 ()
{
	QCPP_ENTERF(14203, 2);
	// void() ad_dguardq_die4 =[ $death4, ad_dguardq_die5 ] {};
	QCPP_STATE(45.0f, G->ad_dguardq_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:283
void ad_dguardq_die5 ()
{
	QCPP_ENTERF(14204, 2);
	// void() ad_dguardq_die5 =[ $death5, ad_dguardq_die6 ] {};
	QCPP_STATE(46.0f, G->ad_dguardq_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:284
void ad_dguardq_die6 ()
{
	QCPP_ENTERF(14205, 2);
	// void() ad_dguardq_die6 =[ $death6, ad_dguardq_die7 ] {};
	QCPP_STATE(47.0f, G->ad_dguardq_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:285
void ad_dguardq_die7 ()
{
	QCPP_ENTERF(14206, 2);
	// void() ad_dguardq_die7 =[ $death7, ad_dguardq_die8 ] {};
	QCPP_STATE(48.0f, G->ad_dguardq_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:286
void ad_dguardq_die8 ()
{
	QCPP_ENTERF(14207, 3);
	// void() ad_dguardq_die8 =[ $death8, ad_dguardq_die9 ] {ad_ai_forward(10);};
	QCPP_STATE(49.0f, G->ad_dguardq_die9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(557972, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:287
void ad_dguardq_die9 ()
{
	QCPP_ENTERF(14208, 3);
	// void() ad_dguardq_die9 =[ $death9, ad_dguardq_die10 ] {ad_ai_forward(11);};
	QCPP_STATE(50.0f, G->ad_dguardq_die10);
	F(OFS_PARM0) = 11.0f;
	QCPP_CALL(557976, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:288
void ad_dguardq_die10 ()
{
	QCPP_ENTERF(14209, 2);
	// void() ad_dguardq_die10 =[ $death10, ad_dguardq_die11 ] {};
	QCPP_STATE(51.0f, G->ad_dguardq_die11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:289
void ad_dguardq_die11 ()
{
	QCPP_ENTERF(14210, 2);
	// void() ad_dguardq_die11 =[ $death11, ad_dguardq_die12 ] {ad_monster_death_postcheck();};
	QCPP_STATE(52.0f, G->ad_dguardq_die12);
	QCPP_CALL(557981, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:290
void ad_dguardq_die12 ()
{
	QCPP_ENTERF(14211, 2);
	// void() ad_dguardq_die12 =[ $death12, ad_dguardq_die12 ] {ad_monster_deadbody_check();};
	QCPP_STATE(53.0f, G->ad_dguardq_die12);
	QCPP_CALL(557984, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:293
void ad_dguardq_dieb1 ()
{
	QCPP_ENTERF(14212, 2);
	// void() ad_dguardq_dieb1 =[ $deathb1, ad_dguardq_dieb2 ] {};
	QCPP_STATE(54.0f, G->ad_dguardq_dieb2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:294
void ad_dguardq_dieb2 ()
{
	QCPP_ENTERF(14213, 2);
	// void() ad_dguardq_dieb2 =[ $deathb2, ad_dguardq_dieb3 ] {ad_monster_check_gib();};
	QCPP_STATE(55.0f, G->ad_dguardq_dieb3);
	QCPP_CALL(557989, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:295
void ad_dguardq_dieb3 ()
{
	QCPP_ENTERF(14214, 2);
	// void() ad_dguardq_dieb3 =[ $deathb3, ad_dguardq_dieb4 ] {ad_monster_check_gib();
	QCPP_STATE(56.0f, G->ad_dguardq_dieb4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 557993, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:297
void ad_dguardq_dieb4 ()
{
	QCPP_ENTERF(14215, 2);
	// void() ad_dguardq_dieb4 =[ $deathb4, ad_dguardq_dieb5 ] {};
	QCPP_STATE(57.0f, G->ad_dguardq_dieb5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:298
void ad_dguardq_dieb5 ()
{
	QCPP_ENTERF(14216, 2);
	// void() ad_dguardq_dieb5 =[ $deathb5, ad_dguardq_dieb6 ] {};
	QCPP_STATE(58.0f, G->ad_dguardq_dieb6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:299
void ad_dguardq_dieb6 ()
{
	QCPP_ENTERF(14217, 2);
	// void() ad_dguardq_dieb6 =[ $deathb6, ad_dguardq_dieb7 ] {};
	QCPP_STATE(59.0f, G->ad_dguardq_dieb7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:300
void ad_dguardq_dieb7 ()
{
	QCPP_ENTERF(14218, 2);
	// void() ad_dguardq_dieb7 =[ $deathb7, ad_dguardq_dieb8 ] {};
	QCPP_STATE(60.0f, G->ad_dguardq_dieb8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:301
void ad_dguardq_dieb8 ()
{
	QCPP_ENTERF(14219, 2);
	// void() ad_dguardq_dieb8 =[ $deathb8, ad_dguardq_dieb9 ] {ad_monster_death_postcheck();};
	QCPP_STATE(61.0f, G->ad_dguardq_dieb9);
	QCPP_CALL(558005, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:302
void ad_dguardq_dieb9 ()
{
	QCPP_ENTERF(14220, 2);
	// void() ad_dguardq_dieb9 =[ $deathb9, ad_dguardq_dieb9 ] {ad_monster_deadbody_check();};
	QCPP_STATE(62.0f, G->ad_dguardq_dieb9);
	QCPP_CALL(558008, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:306
void ad_dguardq_die ()
{
	QCPP_ENTERF(14221, 1);
	float t0;
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// if (random() > 0.5) ad_dguardq_die1 (); // Forward - standard
		t0 = qbi::random() > 0.5f;
		if (QI(t0))
		{
			qc::ad_dguardq_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_dguardq_dieb1 ();     // Backward - standard
		qc::ad_dguardq_dieb1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_dguardquoth.qc:320
void ad_dguardq_sword_sound ()
{
	QCPP_ENTERF(14222, 1);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 558027, F(OFS_RETURN));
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

// ad/ad_mon_dguardquoth.qc:332
void ad_monster_death_guard ()
{
	QCPP_ENTERF(14223, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_dguardq.mdl";   // dguard.mdl (quoth)
	QSETI(G->self, fld::mdl, 558070, QSTR(68960, "progs/mon_dguardq.mdl"));
	// self.ad_headmdl = "progs/h_dguardq.mdl";  // h_dguard.mdl (quoth)
	QSETI(G->self, fld::ad_headmdl, 558072, QSTR(68961, "progs/h_dguardq.mdl"));
	// self.ad_gib1mdl = "progs/w_hknightsword.mdl"; // Unique sword
	QSETI(G->self, fld::ad_gib1mdl, 558074, QSTR(68718, "progs/w_hknightsword.mdl"));
	// self.ad_gib2mdl = "progs/gib_knfoot_l.mdl"; // left foot
	QSETI(G->self, fld::ad_gib2mdl, 558076, QSTR(68455, "progs/gib_knfoot_l.mdl"));
	// self.ad_gib3mdl = "progs/gib_knfoot_r.mdl"; // right foot
	QSETI(G->self, fld::ad_gib3mdl, 558078, QSTR(68456, "progs/gib_knfoot_r.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_DGUARDQ);  // fireball.mdl (quoth)
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_DGUARDQ);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_METALA;
	QSETF(G->self, fld::ad_gib1sound, 558092, G->IID_ANTIGRAV_);
	// if (random() < 0.5) self.ad_gib2mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib2mdl, 558097, G->ad_string_null);
	}
	// if (random() < 0.5) self.ad_gib3mdl = ad_string_null;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib3mdl, 558102, G->ad_string_null);
	}
	// self.ad_idle_sound = "dguard/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 558104, QSTR(68962, "dguard/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_sight_count = 4;
	QSETF(G->self, fld::ad_sight_count, 558108, 4.0f);
	// self.ad_sight_sound = "dguard/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 558110, QSTR(68963, "dguard/sight1.wav"));
	// self.ad_sight_sound2 = "dguard/sight2.wav";
	QSETI(G->self, fld::ad_sight_sound2, 558112, QSTR(68964, "dguard/sight2.wav"));
	// self.ad_sight_sound3 = "dguard/sight3.wav";
	QSETI(G->self, fld::ad_sight_sound3, 558114, QSTR(68965, "dguard/sight3.wav"));
	// self.ad_sight_sound4 = "dguard/sight4.wav";
	QSETI(G->self, fld::ad_sight_sound4, 558116, QSTR(68966, "dguard/sight4.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// precache_sound (self.ad_sight_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound2));
	// precache_sound (self.ad_sight_sound3);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound3));
	// precache_sound (self.ad_sight_sound4);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound4));
	// self.ad_pain_sound = "dguard/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 558126, QSTR(68967, "dguard/pain1.wav"));
	// self.ad_pain_sound2 = "dguard/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 558128, QSTR(68968, "dguard/pain2.wav"));
	// precache_sound (self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound (self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// self.ad_death_sound = "dguard/death1.wav";
	QSETI(G->self, fld::ad_death_sound, 558134, QSTR(68969, "dguard/death1.wav"));
	// self.ad_death_sound2 = "dguard/death2.wav";
	QSETI(G->self, fld::ad_death_sound2, 558136, QSTR(68970, "dguard/death2.wav"));
	// precache_sound (self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound (self.ad_death_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound2));
	// precache_sound ("dguard/fire.wav");
	QBUILTIN(qb::precache_sound, QSTR(68959, "dguard/fire.wav"));
	// precache_sound ("dguard/hit.wav");
	QBUILTIN(qb::precache_sound, QSTR(67646, "dguard/hit.wav"));
	// precache_sound ("dguard/slash.wav");
	QBUILTIN(qb::precache_sound, QSTR(68958, "dguard/slash.wav"));
	// precache_sound ("dguard/slhit.wav");
	QBUILTIN(qb::precache_sound, QSTR(68955, "dguard/slhit.wav"));
	// precache_sound ("dguard/slmiss1.wav");
	QBUILTIN(qb::precache_sound, QSTR(68956, "dguard/slmiss1.wav"));
	// precache_sound ("dguard/slmiss2.wav");
	QBUILTIN(qb::precache_sound, QSTR(68957, "dguard/slmiss2.wav"));
	// precache_sound ("weapons/sword1a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68693, "weapons/sword1a.wav"));
	// precache_sound ("weapons/sword1b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68694, "weapons/sword1b.wav"));
	// precache_sound ("weapons/sword2a.wav");
	QBUILTIN(qb::precache_sound, QSTR(68716, "weapons/sword2a.wav"));
	// precache_sound ("weapons/sword2b.wav");
	QBUILTIN(qb::precache_sound, QSTR(68717, "weapons/sword2b.wav"));
	// self.solid = ad_SOLID_NOT;     // No interaction with world
	QSETF(G->self, fld::solid, 558162, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;   // Static item, no movement
	QSETF(G->self, fld::movetype, 558164, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TALL;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 558169, G->AID_LAVA_NAILS_);
	}
	// if (self.health < 1) self.health = 125;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 558174, 125.0f);
	}
	// self.ad_gibhealth = -40;     // Not easy to gib
	QSETF(G->self, fld::ad_gibhealth, 558176, -40.0f);
	// self.ad_gibbed = ad_FALSE;     // Still in one piece
	QSETF(G->self, fld::ad_gibbed, 558178, 0.0f);
	// self.ad_pain_flinch = 40;     // Medium pain threshold
	QSETF(G->self, fld::ad_pain_flinch, 558180, 40.0f);
	// self.ad_pain_timeout = 1.25;    // Higher than a knight
	QSETF(G->self, fld::ad_pain_timeout, 558182, 1.25f);
	// self.ad_pain_longanim = ad_TRUE;    // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 558184, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;   // Lighter than Hell Knight
	QSETF(G->self, fld::ad_steptype, 558186, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	QSETF(G->self, fld::ad_attack_explosive, 558188, G->TRUE_);
	// self.ad_attack_offset = '20 0 24';   // End of sword
	QSETV3(G->self, fld::ad_attack_offset, 558190, glm::vec3(20.0f, 0.0f, 24.0f));
	// self.ad_poisonous = ad_FALSE;     // No support for this
	QSETF(G->self, fld::ad_poisonous, 558192, 0.0f);
	// self.ad_deathstring = " was slaughtered by a Death Guard\n";
	QSETI(G->self, fld::ad_deathstring, 558194, QSTR(68971, " was slaughtered by a Death Guard\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 558196, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 558198, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 558200, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 558202, 0.0f);
	// self.ad_th_checkattack = ad_DGuardQCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 558204, G->ad_DGuardQCheckAttack);
	// self.ad_th_stand = ad_dguardq_stand1;  // Idling on feet
	QSETI(G->self, fld::ad_th_stand, 558206, G->ad_dguardq_stand1);
	// self.ad_th_walk = ad_dguardq_walk1;  // Walking
	QSETI(G->self, fld::ad_th_walk, 558208, G->ad_dguardq_walk1);
	// self.ad_th_run = ad_dguardq_run1;   // Running
	QSETI(G->self, fld::ad_th_run, 558210, G->ad_dguardq_run1);
	// self.ad_th_melee = ad_dguardq_smash1;  // Sword attack
	QSETI(G->self, fld::ad_th_melee, 558212, G->ad_dguardq_smash1);
	// self.ad_th_charge = ad_dguardq_char_b1; // Charge attack
	QSETI(G->self, fld::ad_th_charge, 558214, G->ad_dguardq_char_b1);
	// self.ad_th_missile = ad_dguardq_magicb1; // Fireball
	QSETI(G->self, fld::ad_th_missile, 558216, G->ad_dguardq_magicb1);
	// self.ad_th_pain = ad_dguardq_pain;  // Stumble and pain
	QSETI(G->self, fld::ad_th_pain, 558218, G->ad_dguardq_pain);
	// self.ad_th_die = ad_dguardq_die;   // Face meets floor
	QSETI(G->self, fld::ad_th_die, 558220, G->ad_dguardq_die);
	// self.ad_classtype = ad_CT_MONDGUARDQ;
	QSETF(G->self, fld::ad_classtype, 558222, G->ad_CT_MONDGUARDQ);
	// self.ad_classgroup = ad_CG_DKNIGHT;  // Classic tincan!
	QSETF(G->self, fld::ad_classgroup, 558224, G->ad_CG_DKNIGHT);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 558226, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_dguardq_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_stand1 ();
	QCPP_DONEG();
}
void ad_dguardq_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_stand2 ();
	QCPP_DONEG();
}
void ad_dguardq_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_stand3 ();
	QCPP_DONEG();
}
void ad_dguardq_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_stand4 ();
	QCPP_DONEG();
}
void ad_dguardq_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_stand5 ();
	QCPP_DONEG();
}
void ad_dguardq_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_stand6 ();
	QCPP_DONEG();
}
void ad_dguardq_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_stand7 ();
	QCPP_DONEG();
}
void ad_dguardq_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_stand8 ();
	QCPP_DONEG();
}
void ad_dguardq_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_stand9 ();
	QCPP_DONEG();
}
void ad_dguardq_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk1 ();
	QCPP_DONEG();
}
void ad_dguardq_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk2 ();
	QCPP_DONEG();
}
void ad_dguardq_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk3 ();
	QCPP_DONEG();
}
void ad_dguardq_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk4 ();
	QCPP_DONEG();
}
void ad_dguardq_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk5 ();
	QCPP_DONEG();
}
void ad_dguardq_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk6 ();
	QCPP_DONEG();
}
void ad_dguardq_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk7 ();
	QCPP_DONEG();
}
void ad_dguardq_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk8 ();
	QCPP_DONEG();
}
void ad_dguardq_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk9 ();
	QCPP_DONEG();
}
void ad_dguardq_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk10 ();
	QCPP_DONEG();
}
void ad_dguardq_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk11 ();
	QCPP_DONEG();
}
void ad_dguardq_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk12 ();
	QCPP_DONEG();
}
void ad_dguardq_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk13 ();
	QCPP_DONEG();
}
void ad_dguardq_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk14 ();
	QCPP_DONEG();
}
void ad_dguardq_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk15 ();
	QCPP_DONEG();
}
void ad_dguardq_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk16 ();
	QCPP_DONEG();
}
void ad_dguardq_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk17 ();
	QCPP_DONEG();
}
void ad_dguardq_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk18 ();
	QCPP_DONEG();
}
void ad_dguardq_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk19 ();
	QCPP_DONEG();
}
void ad_dguardq_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_walk20 ();
	QCPP_DONEG();
}
void ad_dguardq_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_run1 ();
	QCPP_DONEG();
}
void ad_dguardq_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_run2 ();
	QCPP_DONEG();
}
void ad_dguardq_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_run3 ();
	QCPP_DONEG();
}
void ad_dguardq_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_run4 ();
	QCPP_DONEG();
}
void ad_dguardq_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_run5 ();
	QCPP_DONEG();
}
void ad_dguardq_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_run6 ();
	QCPP_DONEG();
}
void ad_dguardq_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_run7 ();
	QCPP_DONEG();
}
void ad_dguardq_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_run8 ();
	QCPP_DONEG();
}
void ad_dguardq_smashforward ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smashforward ();
	QCPP_DONEG();
}
void ad_dguardq_meleesmash ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_meleesmash ();
	QCPP_DONEG();
}
void ad_dguardq_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash1 ();
	QCPP_DONEG();
}
void ad_dguardq_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash2 ();
	QCPP_DONEG();
}
void ad_dguardq_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash3 ();
	QCPP_DONEG();
}
void ad_dguardq_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash4 ();
	QCPP_DONEG();
}
void ad_dguardq_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash5 ();
	QCPP_DONEG();
}
void ad_dguardq_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash6 ();
	QCPP_DONEG();
}
void ad_dguardq_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash7 ();
	QCPP_DONEG();
}
void ad_dguardq_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash8 ();
	QCPP_DONEG();
}
void ad_dguardq_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash9 ();
	QCPP_DONEG();
}
void ad_dguardq_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash10 ();
	QCPP_DONEG();
}
void ad_dguardq_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash11 ();
	QCPP_DONEG();
}
void ad_dguardq_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash12 ();
	QCPP_DONEG();
}
void ad_dguardq_smash13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash13 ();
	QCPP_DONEG();
}
void ad_dguardq_smash14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_smash14 ();
	QCPP_DONEG();
}
void ad_dguardq_char_b1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_char_b1 ();
	QCPP_DONEG();
}
void ad_dguardq_char_b2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_char_b2 ();
	QCPP_DONEG();
}
void ad_dguardq_char_b3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_char_b3 ();
	QCPP_DONEG();
}
void ad_dguardq_char_b4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_char_b4 ();
	QCPP_DONEG();
}
void ad_dguardq_char_b5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_char_b5 ();
	QCPP_DONEG();
}
void ad_dguardq_char_b6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_char_b6 ();
	QCPP_DONEG();
}
void ad_dguardq_fireball ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_fireball ();
	QCPP_DONEG();
}
void ad_dguardq_magicb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb1 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb2 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb3 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb4 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb5 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb6 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb7 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb8 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb9 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb10 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb11 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb12 ();
	QCPP_DONEG();
}
void ad_dguardq_magicb13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_magicb13 ();
	QCPP_DONEG();
}
void ad_dguardq_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_pain1 ();
	QCPP_DONEG();
}
void ad_dguardq_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_pain2 ();
	QCPP_DONEG();
}
void ad_dguardq_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_pain3 ();
	QCPP_DONEG();
}
void ad_dguardq_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_pain4 ();
	QCPP_DONEG();
}
void ad_dguardq_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_pain5 ();
	QCPP_DONEG();
}
void ad_dguardq_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_dguardq_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die1 ();
	QCPP_DONEG();
}
void ad_dguardq_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die2 ();
	QCPP_DONEG();
}
void ad_dguardq_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die3 ();
	QCPP_DONEG();
}
void ad_dguardq_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die4 ();
	QCPP_DONEG();
}
void ad_dguardq_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die5 ();
	QCPP_DONEG();
}
void ad_dguardq_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die6 ();
	QCPP_DONEG();
}
void ad_dguardq_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die7 ();
	QCPP_DONEG();
}
void ad_dguardq_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die8 ();
	QCPP_DONEG();
}
void ad_dguardq_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die9 ();
	QCPP_DONEG();
}
void ad_dguardq_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die10 ();
	QCPP_DONEG();
}
void ad_dguardq_die11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die11 ();
	QCPP_DONEG();
}
void ad_dguardq_die12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die12 ();
	QCPP_DONEG();
}
void ad_dguardq_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_dieb1 ();
	QCPP_DONEG();
}
void ad_dguardq_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_dieb2 ();
	QCPP_DONEG();
}
void ad_dguardq_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_dieb3 ();
	QCPP_DONEG();
}
void ad_dguardq_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_dieb4 ();
	QCPP_DONEG();
}
void ad_dguardq_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_dieb5 ();
	QCPP_DONEG();
}
void ad_dguardq_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_dieb6 ();
	QCPP_DONEG();
}
void ad_dguardq_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_dieb7 ();
	QCPP_DONEG();
}
void ad_dguardq_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_dieb8 ();
	QCPP_DONEG();
}
void ad_dguardq_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_dieb9 ();
	QCPP_DONEG();
}
void ad_dguardq_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_die ();
	QCPP_DONEG();
}
void ad_dguardq_sword_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_dguardq_sword_sound ();
	QCPP_DONEG();
}
void ad_monster_death_guard ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_death_guard ();
	QCPP_DONEG();
}
} // namespace qct
