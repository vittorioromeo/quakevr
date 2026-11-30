// ad_mon_hogremac.cpp -- the game code of QuakeC's ad/ad_mon_hogremac.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_hogremac.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
#include "decls/ad_items.h"
#include "decls/ad_mon_hogreham.h"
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
constexpr int think = 44;
constexpr int ad_meleecontact = 3457;
constexpr int finalangle = 524;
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
constexpr int ad_meleehitsound = 3456;
constexpr int ad_sight_sound = 3512;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int skin = 31;
constexpr int ad_gibtype = 3819;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_steptype = 3559;
constexpr int ad_attack_explosive = 3447;
constexpr int ad_meleerange = 3454;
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

// ad/ad_mon_hogremac.qc:77
void ad_hogremac_stand1 ()
{
	QCPP_ENTERF(16401, 2);
	// void() ad_hogremac_stand1 =[ $stand1, ad_hogremac_stand2 ] {ad_monster_idle_sound(); ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_hogremac_stand2);
	QCPP_CALL(572938, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(572939, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:78
void ad_hogremac_stand2 ()
{
	QCPP_ENTERF(16402, 2);
	// void() ad_hogremac_stand2 =[ $stand2, ad_hogremac_stand3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_hogremac_stand3);
	QCPP_CALL(572942, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:79
void ad_hogremac_stand3 ()
{
	QCPP_ENTERF(16403, 2);
	// void() ad_hogremac_stand3 =[ $stand3, ad_hogremac_stand4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_hogremac_stand4);
	QCPP_CALL(572945, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:80
void ad_hogremac_stand4 ()
{
	QCPP_ENTERF(16404, 2);
	// void() ad_hogremac_stand4 =[ $stand4, ad_hogremac_stand5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_hogremac_stand5);
	QCPP_CALL(572948, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:81
void ad_hogremac_stand5 ()
{
	QCPP_ENTERF(16405, 2);
	// void() ad_hogremac_stand5 =[ $stand5, ad_hogremac_stand6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_hogremac_stand6);
	QCPP_CALL(572951, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:82
void ad_hogremac_stand6 ()
{
	QCPP_ENTERF(16406, 2);
	// void() ad_hogremac_stand6 =[ $stand6, ad_hogremac_stand7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_hogremac_stand7);
	QCPP_CALL(572954, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:83
void ad_hogremac_stand7 ()
{
	QCPP_ENTERF(16407, 2);
	// void() ad_hogremac_stand7 =[ $stand7, ad_hogremac_stand8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_hogremac_stand8);
	QCPP_CALL(572957, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:84
void ad_hogremac_stand8 ()
{
	QCPP_ENTERF(16408, 2);
	// void() ad_hogremac_stand8 =[ $stand8, ad_hogremac_stand1 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_hogremac_stand1);
	QCPP_CALL(572960, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:87
void ad_hogremac_walkB1 ()
{
	QCPP_ENTERF(16409, 3);
	// void() ad_hogremac_walkB1 =[ $walkB1, ad_hogremac_walkB2 ] {ad_ai_walk(4);};
	QCPP_STATE(20.0f, G->ad_hogremac_walkB2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572964, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:88
void ad_hogremac_walkB2 ()
{
	QCPP_ENTERF(16410, 3);
	// void() ad_hogremac_walkB2 =[ $walkB2, ad_hogremac_walkB3 ] {ad_ai_walk(6);};
	QCPP_STATE(21.0f, G->ad_hogremac_walkB3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(572968, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:89
void ad_hogremac_walkB3 ()
{
	QCPP_ENTERF(16411, 2);
	// void() ad_hogremac_walkB3 =[ $walkB3, ad_hogremac_walkB4 ] {ad_monster_idle_sound(); ad_ai_walk(6);};
	QCPP_STATE(22.0f, G->ad_hogremac_walkB4);
	QCPP_CALL(572971, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(572973, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:90
void ad_hogremac_walkB4 ()
{
	QCPP_ENTERF(16412, 3);
	// void() ad_hogremac_walkB4 =[ $walkB4, ad_hogremac_walkB5 ] {ad_ai_walk(4);};
	QCPP_STATE(23.0f, G->ad_hogremac_walkB5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(572977, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:91
void ad_hogremac_walkB5 ()
{
	QCPP_ENTERF(16413, 3);
	// void() ad_hogremac_walkB5 =[ $walkB5, ad_hogremac_walkB6 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(0);};
	QCPP_STATE(24.0f, G->ad_hogremac_walkB6);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(572981, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(572983, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:92
void ad_hogremac_walkB6 ()
{
	QCPP_ENTERF(16414, 3);
	// void() ad_hogremac_walkB6 =[ $walkB6, ad_hogremac_walkB7 ] {ad_ai_walk(0);};
	QCPP_STATE(25.0f, G->ad_hogremac_walkB7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(572987, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:93
void ad_hogremac_walkB7 ()
{
	QCPP_ENTERF(16415, 3);
	// void() ad_hogremac_walkB7 =[ $walkB7, ad_hogremac_walkB8 ] {ad_ai_walk(6);};
	QCPP_STATE(26.0f, G->ad_hogremac_walkB8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(572991, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:94
void ad_hogremac_walkB8 ()
{
	QCPP_ENTERF(16416, 3);
	bool t0;
	// void() ad_hogremac_walkB8 =[ $walkB8, ad_hogremac_walkB9 ] {ad_ai_walk(7);
	QCPP_STATE(27.0f, G->ad_hogremac_walkB9);
	qc::ad_ai_walk(7.0f);
	// if (random() < 0.1) ad_hogremac_sound(1);};
	t0 = qbi::random() < 0.100000001f;
	if (t0)
	{
		qc::ad_hogremac_sound(1.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:96
void ad_hogremac_walkB9 ()
{
	QCPP_ENTERF(16417, 3);
	// void() ad_hogremac_walkB9 =[ $walkB9, ad_hogremac_walkB10] {ad_ai_walk(6);};
	QCPP_STATE(28.0f, G->ad_hogremac_walkB10);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(573004, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:97
void ad_hogremac_walkB10 ()
{
	QCPP_ENTERF(16418, 3);
	// void() ad_hogremac_walkB10 =[ $walkB10, ad_hogremac_walkB11] {ad_ai_walk(2);};
	QCPP_STATE(29.0f, G->ad_hogremac_walkB11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573008, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:98
void ad_hogremac_walkB11 ()
{
	QCPP_ENTERF(16419, 3);
	// void() ad_hogremac_walkB11 =[ $walkB11, ad_hogremac_walkB12] {ad_monster_footstep(ad_FALSE);ad_ai_walk(0);};
	QCPP_STATE(30.0f, G->ad_hogremac_walkB12);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573012, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(573014, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:99
void ad_hogremac_walkB12 ()
{
	QCPP_ENTERF(16420, 3);
	// void() ad_hogremac_walkB12 =[ $walkB12, ad_hogremac_walk1 ] {ad_ai_walk(0);};
	QCPP_STATE(31.0f, G->ad_hogremac_walk1);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(573018, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:102
void ad_hogremac_walk1 ()
{
	QCPP_ENTERF(16421, 3);
	// void() ad_hogremac_walk1 =[ $walk1,  ad_hogremac_walk2 ] {ad_ai_walk(4);};
	QCPP_STATE(8.0f, G->ad_hogremac_walk2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573022, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:103
void ad_hogremac_walk2 ()
{
	QCPP_ENTERF(16422, 3);
	// void() ad_hogremac_walk2 =[ $walk2,  ad_hogremac_walk3 ] {ad_ai_walk(4);};
	QCPP_STATE(9.0f, G->ad_hogremac_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573026, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:104
void ad_hogremac_walk3 ()
{
	QCPP_ENTERF(16423, 2);
	// void() ad_hogremac_walk3 =[ $walk3,  ad_hogremac_walk4 ] {ad_monster_idle_sound(); ad_ai_walk(4);};
	QCPP_STATE(10.0f, G->ad_hogremac_walk4);
	QCPP_CALL(573029, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573031, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:105
void ad_hogremac_walk4 ()
{
	QCPP_ENTERF(16424, 3);
	// void() ad_hogremac_walk4 =[ $walk4,  ad_hogremac_walk5 ] {ad_ai_walk(4);};
	QCPP_STATE(11.0f, G->ad_hogremac_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573035, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:106
void ad_hogremac_walk5 ()
{
	QCPP_ENTERF(16425, 3);
	// void() ad_hogremac_walk5 =[ $walk5,  ad_hogremac_walk6 ] {ad_ai_walk(4);};
	QCPP_STATE(12.0f, G->ad_hogremac_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573039, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:107
void ad_hogremac_walk6 ()
{
	QCPP_ENTERF(16426, 3);
	// void() ad_hogremac_walk6 =[ $walk6,  ad_hogremac_walk7 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(4);};
	QCPP_STATE(13.0f, G->ad_hogremac_walk7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573043, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573045, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:108
void ad_hogremac_walk7 ()
{
	QCPP_ENTERF(16427, 3);
	// void() ad_hogremac_walk7 =[ $walk7,  ad_hogremac_walk8 ] {ad_ai_walk(4);};
	QCPP_STATE(14.0f, G->ad_hogremac_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573049, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:109
void ad_hogremac_walk8 ()
{
	QCPP_ENTERF(16428, 3);
	// void() ad_hogremac_walk8 =[ $walk8,  ad_hogremac_walk9 ] {ad_ai_walk(4);};
	QCPP_STATE(15.0f, G->ad_hogremac_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573053, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:110
void ad_hogremac_walk9 ()
{
	QCPP_ENTERF(16429, 3);
	bool t0;
	// void() ad_hogremac_walk9 =[ $walk9,  ad_hogremac_walk10] {ad_ai_walk(4);
	QCPP_STATE(16.0f, G->ad_hogremac_walk10);
	qc::ad_ai_walk(4.0f);
	// if (random() < 0.1) ad_hogremac_sound(1);};
	t0 = qbi::random() < 0.100000001f;
	if (t0)
	{
		qc::ad_hogremac_sound(1.0f);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:112
void ad_hogremac_walk10 ()
{
	QCPP_ENTERF(16430, 3);
	// void() ad_hogremac_walk10 =[ $walk10, ad_hogremac_walk11] {ad_ai_walk(4);};
	QCPP_STATE(17.0f, G->ad_hogremac_walk11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573066, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:113
void ad_hogremac_walk11 ()
{
	QCPP_ENTERF(16431, 3);
	// void() ad_hogremac_walk11 =[ $walk11, ad_hogremac_walk12] {ad_ai_walk(3);};
	QCPP_STATE(18.0f, G->ad_hogremac_walk12);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(573070, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:114
void ad_hogremac_walk12 ()
{
	QCPP_ENTERF(16432, 3);
	float t0;
	// void() ad_hogremac_walk12 =[ $walk12, ad_hogremac_walk1 ] {ad_monster_footstep(ad_FALSE);
	QCPP_STATE(19.0f, G->ad_hogremac_walk1);
	qc::ad_monster_footstep(G->cVR_OffHand);
	// if (random() < 0.05) self.think = ad_hogremac_walkB1;
	t0 = qbi::random() < 0.0500000007f;
	if (QI(t0))
	{
		QSETI(G->self, fld::think, 573078, G->ad_hogremac_walkB1);
	}
	// ad_ai_walk(4);};
	qc::ad_ai_walk(4.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:119
void ad_hogremac_run1 ()
{
	QCPP_ENTERF(16433, 2);
	// void() ad_hogremac_run1 =[ $run1,  ad_hogremac_run2 ] {ad_monster_idle_sound(); ad_ai_run(8);};
	QCPP_STATE(32.0f, G->ad_hogremac_run2);
	QCPP_CALL(573084, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(573086, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:120
void ad_hogremac_run2 ()
{
	QCPP_ENTERF(16434, 3);
	// void() ad_hogremac_run2 =[ $run2,  ad_hogremac_run3 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(13);};
	QCPP_STATE(33.0f, G->ad_hogremac_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573090, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(573092, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:121
void ad_hogremac_run3 ()
{
	QCPP_ENTERF(16435, 3);
	// void() ad_hogremac_run3 =[ $run3,  ad_hogremac_run4 ] {ad_ai_run(13);};
	QCPP_STATE(34.0f, G->ad_hogremac_run4);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(573096, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:122
void ad_hogremac_run4 ()
{
	QCPP_ENTERF(16436, 3);
	// void() ad_hogremac_run4 =[ $run4,  ad_hogremac_run5 ] {ad_ai_run(13);};
	QCPP_STATE(35.0f, G->ad_hogremac_run5);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(573100, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:123
void ad_hogremac_run5 ()
{
	QCPP_ENTERF(16437, 3);
	// void() ad_hogremac_run5 =[ $run5,  ad_hogremac_run6 ] {ad_ai_run(8);};
	QCPP_STATE(36.0f, G->ad_hogremac_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(573104, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:124
void ad_hogremac_run6 ()
{
	QCPP_ENTERF(16438, 3);
	// void() ad_hogremac_run6 =[ $run6,  ad_hogremac_run7 ] {ad_monster_footstep(ad_FALSE); ad_ai_run(16);};
	QCPP_STATE(37.0f, G->ad_hogremac_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573108, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(573110, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:125
void ad_hogremac_run7 ()
{
	QCPP_ENTERF(16439, 3);
	// void() ad_hogremac_run7 =[ $run7,  ad_hogremac_run8 ] {ad_ai_run(18);};
	QCPP_STATE(38.0f, G->ad_hogremac_run8);
	F(OFS_PARM0) = 18.0f;
	QCPP_CALL(573114, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:126
void ad_hogremac_run8 ()
{
	QCPP_ENTERF(16440, 3);
	// void() ad_hogremac_run8 =[ $run8,  ad_hogremac_run1 ] {ad_ai_run(13);};
	QCPP_STATE(39.0f, G->ad_hogremac_run1);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(573118, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:131
void ad_hogremac_swing1 ()
{
	QCPP_ENTERF(16441, 3);
	// void() ad_hogremac_swing1 =[ $swing1, ad_hogremac_swing2 ] {ad_ai_charge(10);};
	QCPP_STATE(40.0f, G->ad_hogremac_swing2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(573122, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:132
void ad_hogremac_swing2 ()
{
	QCPP_ENTERF(16442, 3);
	// void() ad_hogremac_swing2 =[ $swing2, ad_hogremac_swing3 ] {ad_ai_charge(10);ad_hogremac_sound(4);};
	QCPP_STATE(41.0f, G->ad_hogremac_swing3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(573126, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573128, 1, qct::ad_hogremac_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:133
void ad_hogremac_swing3 ()
{
	QCPP_ENTERF(16443, 3);
	// void() ad_hogremac_swing3 =[ $swing3, ad_hogremac_swing4 ] {ad_ai_charge(6);};
	QCPP_STATE(42.0f, G->ad_hogremac_swing4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(573132, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:134
void ad_hogremac_swing4 ()
{
	QCPP_ENTERF(16444, 3);
	// void() ad_hogremac_swing4 =[ $swing4, ad_hogremac_swing5 ] {ad_ai_charge(6);};
	QCPP_STATE(43.0f, G->ad_hogremac_swing5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(573136, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:135
void ad_hogremac_swing5 ()
{
	QCPP_ENTERF(16445, 3);
	// void() ad_hogremac_swing5 =[ $swing5, ad_hogremac_swing6 ] {ad_ai_charge(7);};
	QCPP_STATE(44.0f, G->ad_hogremac_swing6);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(573140, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:136
void ad_hogremac_swing6 ()
{
	QCPP_ENTERF(16446, 3);
	// void() ad_hogremac_swing6 =[ $swing6, ad_hogremac_swing7 ] {ad_ai_forward(7);
	QCPP_STATE(45.0f, G->ad_hogremac_swing7);
	qc::ad_ai_forward(7.0f);
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(20);self.ad_meleecontact = ad_FALSE;};
	QSETF(G->self, fld::ad_meleecontact, 573145, G->TRUE_);
	qc::ad_ai_meleesmash(20.0f);
	QSETF(G->self, fld::ad_meleecontact, 573149, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:138
void ad_hogremac_swing7 ()
{
	QCPP_ENTERF(16447, 3);
	// void() ad_hogremac_swing7 =[ $swing7, ad_hogremac_swing8 ] {ad_ai_forward(4);ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(46.0f, G->ad_hogremac_swing8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573154, 1, qct::ad_ai_forward);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573156, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:139
void ad_hogremac_swing8 ()
{
	QCPP_ENTERF(16448, 3);
	// void() ad_hogremac_swing8 =[ $swing8, ad_hogremac_swing9 ] {ad_ai_forward(4);};
	QCPP_STATE(47.0f, G->ad_hogremac_swing9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573160, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:140
void ad_hogremac_swing9 ()
{
	QCPP_ENTERF(16449, 3);
	// void() ad_hogremac_swing9 =[ $swing9, ad_hogremac_swing10 ] {ad_ai_forward(4);};
	QCPP_STATE(48.0f, G->ad_hogremac_swing10);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573164, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:141
void ad_hogremac_swing10 ()
{
	QCPP_ENTERF(16450, 3);
	// void() ad_hogremac_swing10=[ $swing10, ad_hogremac_swing11 ] {ad_ai_forward(4);};
	QCPP_STATE(49.0f, G->ad_hogremac_swing11);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573168, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:142
void ad_hogremac_swing11 ()
{
	QCPP_ENTERF(16451, 3);
	// void() ad_hogremac_swing11=[ $swing11, ad_hogremac_swing12 ] {ad_ai_forward(4);};
	QCPP_STATE(50.0f, G->ad_hogremac_swing12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573172, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:143
void ad_hogremac_swing12 ()
{
	QCPP_ENTERF(16452, 2);
	// void() ad_hogremac_swing12=[ $swing12, ad_hogremac_swing13 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(51.0f, G->ad_hogremac_swing13);
	QCPP_CALL(573175, 0, qct::ad_ai_face);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573177, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:144
void ad_hogremac_swing13 ()
{
	QCPP_ENTERF(16453, 2);
	// void() ad_hogremac_swing13=[ $swing13, ad_hogremac_swing14 ] {ad_ai_face();};
	QCPP_STATE(52.0f, G->ad_hogremac_swing14);
	QCPP_CALL(573180, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:145
void ad_hogremac_swing14 ()
{
	QCPP_ENTERF(16454, 2);
	// void() ad_hogremac_swing14=[ $swing14, ad_hogremac_run1 ] {ad_ai_face();};
	QCPP_STATE(53.0f, G->ad_hogremac_run1);
	QCPP_CALL(573183, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:148
void ad_hogremac_smash1 ()
{
	QCPP_ENTERF(16455, 3);
	// void() ad_hogremac_smash1 =[ $smash1, ad_hogremac_smash2 ] {ad_ai_charge(9);};
	QCPP_STATE(54.0f, G->ad_hogremac_smash2);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(573187, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:149
void ad_hogremac_smash2 ()
{
	QCPP_ENTERF(16456, 3);
	// void() ad_hogremac_smash2 =[ $smash2, ad_hogremac_smash3 ] {ad_ai_charge(9);ad_hogreham_sound(1);};
	QCPP_STATE(55.0f, G->ad_hogremac_smash3);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(573191, 1, qct::ad_ai_charge);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(573193, 1, qct::ad_hogreham_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:150
void ad_hogremac_smash3 ()
{
	QCPP_ENTERF(16457, 3);
	// void() ad_hogremac_smash3 =[ $smash3, ad_hogremac_smash4 ] {ad_ai_charge(9);};
	QCPP_STATE(56.0f, G->ad_hogremac_smash4);
	F(OFS_PARM0) = 9.0f;
	QCPP_CALL(573197, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:151
void ad_hogremac_smash4 ()
{
	QCPP_ENTERF(16458, 3);
	// void() ad_hogremac_smash4 =[ $smash4, ad_hogremac_smash5 ] {ad_ai_charge(12);};
	QCPP_STATE(57.0f, G->ad_hogremac_smash5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(573201, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:152
void ad_hogremac_smash5 ()
{
	QCPP_ENTERF(16459, 3);
	// void() ad_hogremac_smash5 =[ $smash5, ad_hogremac_smash6 ] {ad_ai_charge(12);};
	QCPP_STATE(58.0f, G->ad_hogremac_smash6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(573205, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:153
void ad_hogremac_smash6 ()
{
	QCPP_ENTERF(16460, 3);
	// void() ad_hogremac_smash6 =[ $smash6, ad_hogremac_smash7 ] {ad_ai_charge(5);};
	QCPP_STATE(59.0f, G->ad_hogremac_smash7);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(573209, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:154
void ad_hogremac_smash7 ()
{
	QCPP_ENTERF(16461, 3);
	// void() ad_hogremac_smash7 =[ $smash7, ad_hogremac_smash8 ] {ad_ai_charge(5);};
	QCPP_STATE(60.0f, G->ad_hogremac_smash8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(573213, 1, qct::ad_ai_charge);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:155
void ad_hogremac_smash8 ()
{
	QCPP_ENTERF(16462, 2);
	// void() ad_hogremac_smash8 =[ $smash8, ad_hogremac_smash9 ] {ad_ai_face();ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(61.0f, G->ad_hogremac_smash9);
	QCPP_CALL(573216, 0, qct::ad_ai_face);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573218, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:156
void ad_hogremac_smash9 ()
{
	QCPP_ENTERF(16463, 2);
	// void() ad_hogremac_smash9 =[ $smash9, ad_hogremac_smash10 ] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_hogremac_smash10);
	QCPP_CALL(573221, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:157
void ad_hogremac_smash10 ()
{
	QCPP_ENTERF(16464, 2);
	glm::vec3 v0;
	// void() ad_hogremac_smash10=[ $smash10, ad_hogremac_smash11 ] {ad_ai_face();
	QCPP_STATE(63.0f, G->ad_hogremac_smash11);
	qc::ad_ai_face();
	// self.ad_meleecontact = ad_TRUE;ad_ai_meleesmash(30);self.ad_meleecontact = ad_FALSE;
	QSETF(G->self, fld::ad_meleecontact, 573225, G->TRUE_);
	qc::ad_ai_meleesmash(30.0f);
	QSETF(G->self, fld::ad_meleecontact, 573229, 0.0f);
	// makevectors (self.angles);    // Put impact infront of ogre
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.finalangle = self.origin + (v_forward * 56) + (-v_up * 22);
	v0 = E(G->self)->origin + (G->v_forward * 56.0f);
	QSETV3(G->self, fld::finalangle, 573239, v0 + ((glm::vec3(0.0f, 0.0f, 0.0f) - G->v_up) * 22.0f));
	// ad_particle_explode(self.finalangle, 24, 0.5, ad_PARTICLE_BURST_FIRE, ad_PARTICLE_BURST_SHOCKWAVE);
	qc::ad_particle_explode(E(G->self)->finalangle, 24.0f, 0.5f, G->FL_MONSTER_, G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_);
	// sound (self, ad_CHAN_WEAPON, "ogre/ham_hit.wav", 1, ad_ATTN_IDLE);
	qc::sound(G->self, G->TRUE_, QSTR(69224, "ogre/ham_hit.wav"), 1.0f, G->VR_ATT_DAGGER_);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:164
void ad_hogremac_smash11 ()
{
	QCPP_ENTERF(16465, 2);
	// void() ad_hogremac_smash11=[ $smash11, ad_hogremac_smash12 ] {};
	QCPP_STATE(64.0f, G->ad_hogremac_smash12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:165
void ad_hogremac_smash12 ()
{
	QCPP_ENTERF(16466, 2);
	// void() ad_hogremac_smash12=[ $smash12, ad_hogremac_smash13 ] {};
	QCPP_STATE(65.0f, G->ad_hogremac_smash13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:166
void ad_hogremac_smash13 ()
{
	QCPP_ENTERF(16467, 2);
	// void() ad_hogremac_smash13=[ $smash13, ad_hogremac_smash14 ] {ad_ai_face();};
	QCPP_STATE(66.0f, G->ad_hogremac_smash14);
	QCPP_CALL(573259, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:167
void ad_hogremac_smash14 ()
{
	QCPP_ENTERF(16468, 2);
	// void() ad_hogremac_smash14=[ $smash14, ad_hogremac_run1 ] {ad_ai_face();};
	QCPP_STATE(67.0f, G->ad_hogremac_run1);
	QCPP_CALL(573262, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:171
void ad_hogremac_melee ()
{
	QCPP_ENTERF(16469, 4);
	// self.ad_pain_finished = time + 2;
	QSETF(G->self, fld::ad_pain_finished, 573265, G->time + 2.0f);
	// self.lip = random();
	F(OFS_RETURN) = qbi::random();
	QSETF(G->self, fld::lip, 573268, F(OFS_RETURN));
	// if (self.lip < 0.5) ad_hogremac_smash1();
	if (E(G->self)->lip < 0.5f)
	{
		qc::ad_hogremac_smash1();
		// };
		QCPP_LEAVE(); return;
	}
	// else ad_hogremac_swing1();
	qc::ad_hogremac_swing1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:235
void ad_hogremac_shoot1 ()
{
	QCPP_ENTERF(16470, 2);
	// void() ad_hogremac_shoot1 =[ $shoot1,  ad_hogremac_shoot2 ] {ad_ai_face();
	QCPP_STATE(76.0f, G->ad_hogremac_shoot2);
	qc::ad_ai_face();
	// ad_MonsterGrenadeSound(); self.ad_attack_speed = ad_MonsterGrenadeSpeed();
	qc::ad_MonsterGrenadeSound();
	F(OFS_RETURN) = qc::ad_MonsterGrenadeSpeed();
	QSETF(G->self, fld::ad_attack_speed, 573281, F(OFS_RETURN));
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 573289, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:238
void ad_hogremac_shoot2 ()
{
	QCPP_ENTERF(16471, 2);
	// void() ad_hogremac_shoot2 =[ $shoot2,  ad_hogremac_shoot3 ] {ad_ai_face();
	QCPP_STATE(77.0f, G->ad_hogremac_shoot3);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 573300, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:240
void ad_hogremac_shoot3 ()
{
	QCPP_ENTERF(16472, 2);
	// void() ad_hogremac_shoot3 =[ $shoot3,  ad_hogremac_shoot4 ] {ad_ai_face();
	QCPP_STATE(78.0f, G->ad_hogremac_shoot4);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, self.ad_attack_speed); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 573311, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:242
void ad_hogremac_shoot4 ()
{
	QCPP_ENTERF(16473, 2);
	// void() ad_hogremac_shoot4 =[ $shoot4,  ad_hogremac_shoot5 ] {ad_ai_face();
	QCPP_STATE(79.0f, G->ad_hogremac_shoot5);
	qc::ad_ai_face();
	// ad_MonsterFireGrenade(self.origin, self.enemy.origin);};
	qc::ad_MonsterFireGrenade(E(G->self)->origin, E(E(G->self)->enemy)->origin);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:244
void ad_hogremac_shoot5 ()
{
	QCPP_ENTERF(16474, 2);
	// void() ad_hogremac_shoot5 =[ $shoot5,  ad_hogremac_shoot6 ] {ad_ai_face();};
	QCPP_STATE(80.0f, G->ad_hogremac_shoot6);
	QCPP_CALL(573322, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:245
void ad_hogremac_shoot6 ()
{
	QCPP_ENTERF(16475, 2);
	// void() ad_hogremac_shoot6 =[ $shoot6,  ad_hogremac_shoot7 ] {ad_ai_face();};
	QCPP_STATE(81.0f, G->ad_hogremac_shoot7);
	QCPP_CALL(573325, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:246
void ad_hogremac_shoot7 ()
{
	QCPP_ENTERF(16476, 2);
	// void() ad_hogremac_shoot7 =[ $shoot7,  ad_hogremac_run1 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_hogremac_run1);
	QCPP_CALL(573328, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:251
void ad_hogremac_painA1 ()
{
	QCPP_ENTERF(16477, 2);
	// void() ad_hogremac_painA1 =[ $painA1, ad_hogremac_painA2 ] {};
	QCPP_STATE(89.0f, G->ad_hogremac_painA2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:252
void ad_hogremac_painA2 ()
{
	QCPP_ENTERF(16478, 2);
	// void() ad_hogremac_painA2 =[ $painA2, ad_hogremac_painA3 ] {};
	QCPP_STATE(90.0f, G->ad_hogremac_painA3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:253
void ad_hogremac_painA3 ()
{
	QCPP_ENTERF(16479, 2);
	// void() ad_hogremac_painA3 =[ $painA3, ad_hogremac_painA4 ] {};
	QCPP_STATE(91.0f, G->ad_hogremac_painA4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:254
void ad_hogremac_painA4 ()
{
	QCPP_ENTERF(16480, 2);
	// void() ad_hogremac_painA4 =[ $painA4, ad_hogremac_painA5 ] {};
	QCPP_STATE(92.0f, G->ad_hogremac_painA5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:255
void ad_hogremac_painA5 ()
{
	QCPP_ENTERF(16481, 2);
	// void() ad_hogremac_painA5 =[ $painA5, ad_hogremac_run1  ] {};
	QCPP_STATE(93.0f, G->ad_hogremac_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:260
void ad_hogremac_painB1 ()
{
	QCPP_ENTERF(16482, 3);
	// void() ad_hogremac_painB1 =[ $painB1, ad_hogremac_painB2 ] {ad_ai_pain(7);};
	QCPP_STATE(94.0f, G->ad_hogremac_painB2);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(573342, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:261
void ad_hogremac_painB2 ()
{
	QCPP_ENTERF(16483, 3);
	// void() ad_hogremac_painB2 =[ $painB2, ad_hogremac_painB3 ] {ad_ai_pain(5);};
	QCPP_STATE(95.0f, G->ad_hogremac_painB3);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(573346, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:262
void ad_hogremac_painB3 ()
{
	QCPP_ENTERF(16484, 2);
	// void() ad_hogremac_painB3 =[ $painB3, ad_hogremac_painB4 ] {};
	QCPP_STATE(96.0f, G->ad_hogremac_painB4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:263
void ad_hogremac_painB4 ()
{
	QCPP_ENTERF(16485, 3);
	// void() ad_hogremac_painB4 =[ $painB4, ad_hogremac_painB5 ] {ad_monster_footstep(ad_FALSE); };
	QCPP_STATE(97.0f, G->ad_hogremac_painB5);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573352, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:264
void ad_hogremac_painB5 ()
{
	QCPP_ENTERF(16486, 2);
	// void() ad_hogremac_painB5 =[ $painB5, ad_hogremac_painB6 ] {};
	QCPP_STATE(98.0f, G->ad_hogremac_painB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:265
void ad_hogremac_painB6 ()
{
	QCPP_ENTERF(16487, 3);
	// void() ad_hogremac_painB6 =[ $painB6, ad_hogremac_painB7 ] {ad_ai_forward(2);};
	QCPP_STATE(99.0f, G->ad_hogremac_painB7);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573358, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:266
void ad_hogremac_painB7 ()
{
	QCPP_ENTERF(16488, 3);
	// void() ad_hogremac_painB7 =[ $painB7, ad_hogremac_painB8 ] {ad_ai_forward(2);};
	QCPP_STATE(100.0f, G->ad_hogremac_painB8);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573362, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:267
void ad_hogremac_painB8 ()
{
	QCPP_ENTERF(16489, 3);
	// void() ad_hogremac_painB8 =[ $painB8, ad_hogremac_painB9 ] {ad_ai_forward(2);};
	QCPP_STATE(101.0f, G->ad_hogremac_painB9);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573366, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:268
void ad_hogremac_painB9 ()
{
	QCPP_ENTERF(16490, 3);
	// void() ad_hogremac_painB9 =[ $painB9, ad_hogremac_painB10 ] {ad_ai_forward(2);};
	QCPP_STATE(102.0f, G->ad_hogremac_painB10);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573370, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:269
void ad_hogremac_painB10 ()
{
	QCPP_ENTERF(16491, 3);
	// void() ad_hogremac_painB10=[ $painB10, ad_hogremac_painB11 ] {ad_ai_forward(2);};
	QCPP_STATE(103.0f, G->ad_hogremac_painB11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573374, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:270
void ad_hogremac_painB11 ()
{
	QCPP_ENTERF(16492, 3);
	// void() ad_hogremac_painB11=[ $painB11, ad_hogremac_painB12 ] {ad_ai_forward(2);};
	QCPP_STATE(104.0f, G->ad_hogremac_painB12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573378, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:271
void ad_hogremac_painB12 ()
{
	QCPP_ENTERF(16493, 3);
	// void() ad_hogremac_painB12=[ $painB12, ad_hogremac_painB13 ] {ad_ai_forward(2);};
	QCPP_STATE(105.0f, G->ad_hogremac_painB13);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573382, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:272
void ad_hogremac_painB13 ()
{
	QCPP_ENTERF(16494, 3);
	// void() ad_hogremac_painB13=[ $painB13, ad_hogremac_run1    ] {ad_monster_footstep(ad_FALSE); ad_ai_forward(2);};
	QCPP_STATE(106.0f, G->ad_hogremac_run1);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573386, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573388, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:277
void ad_hogremac_painC1 ()
{
	QCPP_ENTERF(16495, 3);
	// void() ad_hogremac_painC1 =[ $painC1, ad_hogremac_painC2 ] {ad_ai_pain(5);};
	QCPP_STATE(107.0f, G->ad_hogremac_painC2);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(573392, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:278
void ad_hogremac_painC2 ()
{
	QCPP_ENTERF(16496, 3);
	// void() ad_hogremac_painC2 =[ $painC2, ad_hogremac_painC3 ] {ad_ai_pain(2);};
	QCPP_STATE(108.0f, G->ad_hogremac_painC3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(573396, 1, qct::ad_ai_pain);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:279
void ad_hogremac_painC3 ()
{
	QCPP_ENTERF(16497, 2);
	// void() ad_hogremac_painC3 =[ $painC3, ad_hogremac_painC4 ] {};
	QCPP_STATE(109.0f, G->ad_hogremac_painC4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:280
void ad_hogremac_painC4 ()
{
	QCPP_ENTERF(16498, 2);
	// void() ad_hogremac_painC4 =[ $painC4, ad_hogremac_painC5 ] {};
	QCPP_STATE(110.0f, G->ad_hogremac_painC5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:281
void ad_hogremac_painC5 ()
{
	QCPP_ENTERF(16499, 3);
	// void() ad_hogremac_painC5 =[ $painC5, ad_hogremac_painC6 ] {ad_hogremac_sound(3);}; // Ogre hits floor
	QCPP_STATE(111.0f, G->ad_hogremac_painC6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(573404, 1, qct::ad_hogremac_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:282
void ad_hogremac_painC6 ()
{
	QCPP_ENTERF(16500, 2);
	// void() ad_hogremac_painC6 =[ $painC6, ad_hogremac_painC7 ] {};
	QCPP_STATE(112.0f, G->ad_hogremac_painC7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:283
void ad_hogremac_painC7 ()
{
	QCPP_ENTERF(16501, 2);
	// void() ad_hogremac_painC7 =[ $painC7, ad_hogremac_painC8 ] {};
	QCPP_STATE(113.0f, G->ad_hogremac_painC8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:284
void ad_hogremac_painC8 ()
{
	QCPP_ENTERF(16502, 2);
	// void() ad_hogremac_painC8 =[ $painC8, ad_hogremac_painC9 ] {};
	QCPP_STATE(114.0f, G->ad_hogremac_painC9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:285
void ad_hogremac_painC9 ()
{
	QCPP_ENTERF(16503, 2);
	// void() ad_hogremac_painC9 =[ $painC9, ad_hogremac_painC10] {};
	QCPP_STATE(115.0f, G->ad_hogremac_painC10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:286
void ad_hogremac_painC10 ()
{
	QCPP_ENTERF(16504, 3);
	// void() ad_hogremac_painC10=[ $painC10, ad_hogremac_painC11] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(116.0f, G->ad_hogremac_painC11);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573416, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:287
void ad_hogremac_painC11 ()
{
	QCPP_ENTERF(16505, 2);
	// void() ad_hogremac_painC11=[ $painC11, ad_hogremac_painC12] {};
	QCPP_STATE(117.0f, G->ad_hogremac_painC12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:288
void ad_hogremac_painC12 ()
{
	QCPP_ENTERF(16506, 2);
	// void() ad_hogremac_painC12=[ $painC12, ad_hogremac_painC13] {};
	QCPP_STATE(118.0f, G->ad_hogremac_painC13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:289
void ad_hogremac_painC13 ()
{
	QCPP_ENTERF(16507, 3);
	// void() ad_hogremac_painC13=[ $painC13, ad_hogremac_painC14] {ad_monster_footstep(ad_FALSE);ad_ai_forward(3);};
	QCPP_STATE(119.0f, G->ad_hogremac_painC14);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(573424, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(573426, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:290
void ad_hogremac_painC14 ()
{
	QCPP_ENTERF(16508, 3);
	// void() ad_hogremac_painC14=[ $painC14, ad_hogremac_painC15] {ad_ai_forward(4);};
	QCPP_STATE(120.0f, G->ad_hogremac_painC15);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573430, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:291
void ad_hogremac_painC15 ()
{
	QCPP_ENTERF(16509, 3);
	// void() ad_hogremac_painC15=[ $painC15, ad_hogremac_painC16] {ad_ai_forward(4);};
	QCPP_STATE(121.0f, G->ad_hogremac_painC16);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573434, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:292
void ad_hogremac_painC16 ()
{
	QCPP_ENTERF(16510, 3);
	// void() ad_hogremac_painC16=[ $painC16, ad_hogremac_painC17] {ad_ai_forward(5);};
	QCPP_STATE(122.0f, G->ad_hogremac_painC17);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(573438, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:293
void ad_hogremac_painC17 ()
{
	QCPP_ENTERF(16511, 3);
	// void() ad_hogremac_painC17=[ $painC17, ad_hogremac_run1 ] {ad_ai_forward(4);};
	QCPP_STATE(123.0f, G->ad_hogremac_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573442, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:297
void ad_hogremac_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(16512, 3);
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
			QSETF(G->self, fld::lip, 573460, F(OFS_RETURN));
			// if (self.lip < 0.65) ad_hogremac_painA1 ();
			if (E(G->self)->lip < 0.649999976f)
			{
				qc::ad_hogremac_painA1();
				// else if (self.lip < 0.85) {
			}
			else if (E(G->self)->lip < 0.850000024f)
			{
				// self.ad_pain_finished = time + 2;
				QSETF(G->self, fld::ad_pain_finished, 573471, G->time + 2.0f);
				// ad_hogremac_painB1 ();
				qc::ad_hogremac_painB1();
				// else {
				// self.ad_pain_finished = time + 2;
			}
			else
			{
				QSETF(G->self, fld::ad_pain_finished, 573476, G->time + 2.0f);
				// ad_hogremac_painC1 ();
				qc::ad_hogremac_painC1();
				// if (self.ad_pain_check == 2) {
			}
		}
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 573482, 0.0f);
			// if (random() < 0.5) {
			t0 = qbi::random() < 0.5f;
			if (QI(t0))
			{
				// self.ad_pain_finished = time + 1.3;
				QSETF(G->self, fld::ad_pain_finished, 573488, G->time + 1.29999995f);
				// ad_hogremac_painC1 (); // Fall to ground
				qc::ad_hogremac_painC1();
				// };
				QCPP_LEAVE(); return;
			}
			// self.ad_pain_finished = time + 1.7;
			QSETF(G->self, fld::ad_pain_finished, 573493, G->time + 1.70000005f);
			// ad_hogremac_painB1 (); // Stagger backwards
			qc::ad_hogremac_painB1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:338
void ad_hogremac_dieA1 ()
{
	QCPP_ENTERF(16513, 3);
	// void() ad_hogremac_dieA1 =[ $deathA1, ad_hogremac_dieA2 ] {ad_ai_forward(14);};
	QCPP_STATE(132.0f, G->ad_hogremac_dieA2);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573499, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:339
void ad_hogremac_dieA2 ()
{
	QCPP_ENTERF(16514, 2);
	// void() ad_hogremac_dieA2 =[ $deathA2, ad_hogremac_dieA3 ] {ad_monster_check_gib();ad_ai_forward(14);};
	QCPP_STATE(133.0f, G->ad_hogremac_dieA3);
	QCPP_CALL(573502, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(573504, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:340
void ad_hogremac_dieA3 ()
{
	QCPP_ENTERF(16515, 2);
	// void() ad_hogremac_dieA3 =[ $deathA3, ad_hogremac_dieA4 ] {ad_monster_check_gib();ad_ai_forward(3);
	QCPP_STATE(134.0f, G->ad_hogremac_dieA4);
	qc::ad_monster_check_gib();
	qc::ad_ai_forward(3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	QSETF(G->self, fld::solid, 573510, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:342
void ad_hogremac_dieA4 ()
{
	QCPP_ENTERF(16516, 3);
	// void() ad_hogremac_dieA4 =[ $deathA4, ad_hogremac_dieA5 ] {ad_ai_forward(1);};
	QCPP_STATE(135.0f, G->ad_hogremac_dieA5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(573518, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:343
void ad_hogremac_dieA5 ()
{
	QCPP_ENTERF(16517, 3);
	// void() ad_hogremac_dieA5 =[ $deathA5, ad_hogremac_dieA6 ] {ad_ai_forward(1);};
	QCPP_STATE(136.0f, G->ad_hogremac_dieA6);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(573522, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:344
void ad_hogremac_dieA6 ()
{
	QCPP_ENTERF(16518, 3);
	// void() ad_hogremac_dieA6 =[ $deathA6, ad_hogremac_dieA7 ] {ad_ai_forward(1);};
	QCPP_STATE(137.0f, G->ad_hogremac_dieA7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(573526, 1, qct::ad_ai_forward);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:345
void ad_hogremac_dieA7 ()
{
	QCPP_ENTERF(16519, 2);
	// void() ad_hogremac_dieA7 =[ $deathA7, ad_hogremac_dieA8 ] {};
	QCPP_STATE(138.0f, G->ad_hogremac_dieA8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:346
void ad_hogremac_dieA8 ()
{
	QCPP_ENTERF(16520, 3);
	// void() ad_hogremac_dieA8 =[ $deathA8, ad_hogremac_dieA9 ] {ad_hogremac_sound(3);}; // Chainsaw hits floor
	QCPP_STATE(139.0f, G->ad_hogremac_dieA9);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(573532, 1, qct::ad_hogremac_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:347
void ad_hogremac_dieA9 ()
{
	QCPP_ENTERF(16521, 2);
	// void() ad_hogremac_dieA9 =[ $deathA9, ad_hogremac_dieA10 ] {ad_monster_death_postcheck();};
	QCPP_STATE(140.0f, G->ad_hogremac_dieA10);
	QCPP_CALL(573535, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:348
void ad_hogremac_dieA10 ()
{
	QCPP_ENTERF(16522, 2);
	// void() ad_hogremac_dieA10 =[ $deathA10, ad_hogremac_dieA10 ] {ad_monster_deadbody_check();};
	QCPP_STATE(141.0f, G->ad_hogremac_dieA10);
	QCPP_CALL(573538, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:353
void ad_hogremac_dieB1 ()
{
	QCPP_ENTERF(16523, 3);
	// void() ad_hogremac_dieB1 =[ $deathB1, ad_hogremac_dieB2 ] {ad_ai_back(4);};
	QCPP_STATE(142.0f, G->ad_hogremac_dieB2);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(573542, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:354
void ad_hogremac_dieB2 ()
{
	QCPP_ENTERF(16524, 2);
	// void() ad_hogremac_dieB2 =[ $deathB2, ad_hogremac_dieB3 ] {ad_monster_check_gib();ad_ai_back(10);};
	QCPP_STATE(143.0f, G->ad_hogremac_dieB3);
	QCPP_CALL(573545, 0, qct::ad_monster_check_gib);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(573547, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:355
void ad_hogremac_dieB3 ()
{
	QCPP_ENTERF(16525, 2);
	// void() ad_hogremac_dieB3 =[ $deathB3, ad_hogremac_dieB4 ] {ad_monster_check_gib();ad_ai_back(3);
	QCPP_STATE(144.0f, G->ad_hogremac_dieB4);
	qc::ad_monster_check_gib();
	qc::ad_ai_back(3.0f);
	// self.solid = ad_SOLID_NOT; if (!self.ad_gibbed) ad_DropBackpack(); };
	QSETF(G->self, fld::solid, 573553, 0.0f);
	if (!QI(E(G->self)->ad_gibbed))
	{
		qc::ad_DropBackpack();
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:357
void ad_hogremac_dieB4 ()
{
	QCPP_ENTERF(16526, 3);
	// void() ad_hogremac_dieB4 =[ $deathB4, ad_hogremac_dieB5 ] {ad_ai_back(1);};
	QCPP_STATE(145.0f, G->ad_hogremac_dieB5);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(573561, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:358
void ad_hogremac_dieB5 ()
{
	QCPP_ENTERF(16527, 2);
	// void() ad_hogremac_dieB5 =[ $deathB5, ad_hogremac_dieB6 ] {};
	QCPP_STATE(146.0f, G->ad_hogremac_dieB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:359
void ad_hogremac_dieB6 ()
{
	QCPP_ENTERF(16528, 2);
	// void() ad_hogremac_dieB6 =[ $deathB6, ad_hogremac_dieB7 ] {};
	QCPP_STATE(147.0f, G->ad_hogremac_dieB7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:360
void ad_hogremac_dieB7 ()
{
	QCPP_ENTERF(16529, 3);
	// void() ad_hogremac_dieB7 =[ $deathB7, ad_hogremac_dieB8 ] {ad_ai_back(1);};
	QCPP_STATE(148.0f, G->ad_hogremac_dieB8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(573569, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:361
void ad_hogremac_dieB8 ()
{
	QCPP_ENTERF(16530, 3);
	// void() ad_hogremac_dieB8 =[ $deathB8, ad_hogremac_dieB9 ] {ad_ai_back(1);};
	QCPP_STATE(149.0f, G->ad_hogremac_dieB9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(573573, 1, qct::ad_ai_back);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:362
void ad_hogremac_dieB9 ()
{
	QCPP_ENTERF(16531, 3);
	// void() ad_hogremac_dieB9 =[ $deathB9, ad_hogremac_dieB10] {ad_hogremac_sound(3);}; // Chainsaw hits floor
	QCPP_STATE(150.0f, G->ad_hogremac_dieB10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(573577, 1, qct::ad_hogremac_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:363
void ad_hogremac_dieB10 ()
{
	QCPP_ENTERF(16532, 2);
	// void() ad_hogremac_dieB10=[ $deathB10, ad_hogremac_dieB11] {};
	QCPP_STATE(151.0f, G->ad_hogremac_dieB11);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:364
void ad_hogremac_dieB11 ()
{
	QCPP_ENTERF(16533, 2);
	// void() ad_hogremac_dieB11=[ $deathB11, ad_hogremac_dieB12] {};
	QCPP_STATE(152.0f, G->ad_hogremac_dieB12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:365
void ad_hogremac_dieB12 ()
{
	QCPP_ENTERF(16534, 2);
	// void() ad_hogremac_dieB12=[ $deathB12, ad_hogremac_dieB13] {};
	QCPP_STATE(153.0f, G->ad_hogremac_dieB13);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:366
void ad_hogremac_dieB13 ()
{
	QCPP_ENTERF(16535, 2);
	// void() ad_hogremac_dieB13=[ $deathB13, ad_hogremac_dieB14] {ad_monster_death_postcheck();};
	QCPP_STATE(154.0f, G->ad_hogremac_dieB14);
	QCPP_CALL(573586, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:367
void ad_hogremac_dieB14 ()
{
	QCPP_ENTERF(16536, 2);
	// void() ad_hogremac_dieB14=[ $deathB14, ad_hogremac_dieB14] {ad_monster_deadbody_check();};
	QCPP_STATE(155.0f, G->ad_hogremac_dieB14);
	QCPP_CALL(573589, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:371
void ad_hogremac_die ()
{
	QCPP_ENTERF(16537, 1);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// if (self.lip < 0.5) ad_hogremac_dieA1();
		if (E(G->self)->lip < 0.5f)
		{
			qc::ad_hogremac_dieA1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_hogremac_dieB1();
		qc::ad_hogremac_dieB1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:384
void ad_hogremac_sound (float ad_soundtype)
{
	QCPP_ENTERF(16538, 2);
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

// ad/ad_mon_hogremac.qc:396
void ad_hogremac_wakeup1a ()
{
	QCPP_ENTERF(16539, 2);
	// void() ad_hogremac_wakeup1a =[ $smash7,  ad_hogremac_wakeup2a ] {ad_monster_sightsound();};
	QCPP_STATE(60.0f, G->ad_hogremac_wakeup2a);
	QCPP_CALL(573644, 0, qct::ad_monster_sightsound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:397
void ad_hogremac_wakeup2a ()
{
	QCPP_ENTERF(16540, 2);
	// void() ad_hogremac_wakeup2a =[ $smash6,  ad_hogremac_wakeup3a ] {};
	QCPP_STATE(59.0f, G->ad_hogremac_wakeup3a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:398
void ad_hogremac_wakeup3a ()
{
	QCPP_ENTERF(16541, 2);
	// void() ad_hogremac_wakeup3a =[ $smash8,  ad_hogremac_wakeup4a ] {};
	QCPP_STATE(61.0f, G->ad_hogremac_wakeup4a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:399
void ad_hogremac_wakeup4a ()
{
	QCPP_ENTERF(16542, 2);
	// void() ad_hogremac_wakeup4a =[ $smash9,  ad_hogremac_wakeup5a ] {};
	QCPP_STATE(62.0f, G->ad_hogremac_wakeup5a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:400
void ad_hogremac_wakeup5a ()
{
	QCPP_ENTERF(16543, 2);
	// void() ad_hogremac_wakeup5a =[ $smash10,  ad_hogremac_wakeup6a ] {};
	QCPP_STATE(63.0f, G->ad_hogremac_wakeup6a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:401
void ad_hogremac_wakeup6a ()
{
	QCPP_ENTERF(16544, 2);
	// void() ad_hogremac_wakeup6a =[ $smash11,  ad_hogremac_wakeup7a ] {};
	QCPP_STATE(64.0f, G->ad_hogremac_wakeup7a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:402
void ad_hogremac_wakeup7a ()
{
	QCPP_ENTERF(16545, 2);
	// void() ad_hogremac_wakeup7a =[ $smash12,  ad_hogremac_wakeup8a ] {};
	QCPP_STATE(65.0f, G->ad_hogremac_wakeup8a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:403
void ad_hogremac_wakeup8a ()
{
	QCPP_ENTERF(16546, 2);
	// void() ad_hogremac_wakeup8a =[ $smash13,  ad_hogremac_wakeup9a ] {};
	QCPP_STATE(66.0f, G->ad_hogremac_wakeup9a);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:404
void ad_hogremac_wakeup9a ()
{
	QCPP_ENTERF(16547, 2);
	// void() ad_hogremac_wakeup9a =[ $smash14,  ad_hogremac_run1 ] {};
	QCPP_STATE(67.0f, G->ad_hogremac_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_hogremac.qc:417
void ad_monster_hogremac ()
{
	QCPP_ENTERF(16548, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_hogremac.mdl";  // New Ogre Model
	QSETI(G->self, fld::mdl, 573666, QSTR(69231, "progs/mon_hogremac.mdl"));
	// self.ad_headmdl = "progs/h_hogre.mdl";   // Large Head
	QSETI(G->self, fld::ad_headmdl, 573668, QSTR(69222, "progs/h_hogre.mdl"));
	// self.ad_gib1mdl = "progs/w_ogremac.mdl";  // Heavy Mace
	QSETI(G->self, fld::ad_gib1mdl, 573670, QSTR(69232, "progs/w_ogremac.mdl"));
	// self.ad_gib2mdl = "progs/gib_ogfoot1.mdl";  // Left foot
	QSETI(G->self, fld::ad_gib2mdl, 573672, QSTR(68742, "progs/gib_ogfoot1.mdl"));
	// self.ad_gib3mdl = "progs/gib_ogfoot2.mdl";  // Right foot
	QSETI(G->self, fld::ad_gib3mdl, 573674, QSTR(68743, "progs/gib_ogfoot2.mdl"));
	// self.ad_gib4mdl = "progs/w_ogregl.mdl";  // Grenade Launcher
	QSETI(G->self, fld::ad_gib4mdl, 573676, QSTR(68744, "progs/w_ogregl.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (ad_MODEL_PROJ_GRENADE);
	QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADE);
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// precache_model (self.ad_gib3mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib3mdl));
	// precache_model (self.ad_gib4mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib4mdl));
	// self.ad_gib1sound = ad_GIB_IMPACT_WOOD;
	QSETF(G->self, fld::ad_gib1sound, 573692, G->VR_MELEE_JUMP_);
	// if (random() < 0.5) self.ad_gib1mdl = self.ad_gib4mdl;
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		QSETI(G->self, fld::ad_gib1mdl, 573698, E(G->self)->ad_gib4mdl);
	}
	// self.ad_gib4mdl = "";
	QSETI(G->self, fld::ad_gib4mdl, 573700, QSTR(53425, ""));
	// self.ad_idle_sound = "ogre/ogidle.wav";
	QSETI(G->self, fld::ad_idle_sound, 573702, QSTR(55578, "ogre/ogidle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// self.ad_idle_soundcom = "ogre/ogidle2.wav";
	QSETI(G->self, fld::ad_idle_soundcom, 573706, QSTR(55579, "ogre/ogidle2.wav"));
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_soundcom));
	// precache_sound ("ogre/ogdrag.wav");  // Chainsaw scrap on floor sound
	QBUILTIN(qb::precache_sound, QSTR(53625, "ogre/ogdrag.wav"));
	// self.ad_death_sound = "ogre/ogdth.wav";
	QSETI(G->self, fld::ad_death_sound, 573712, QSTR(55577, "ogre/ogdth.wav"));
	// precache_sound (self.ad_death_sound);  // Death sound
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// self.ad_pain_sound = "ogre/ogpain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 573716, QSTR(55580, "ogre/ogpain1.wav"));
	// precache_sound (self.ad_pain_sound);  // Pain
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound ("ogre/ogsawatk.wav"); // Attack
	QBUILTIN(qb::precache_sound, QSTR(55581, "ogre/ogsawatk.wav"));
	// precache_sound ("ogre/ham_swipe.wav"); // mace swipe
	QBUILTIN(qb::precache_sound, QSTR(69226, "ogre/ham_swipe.wav"));
	// precache_sound ("ogre/ham_hit.wav"); // mace hit ground
	QBUILTIN(qb::precache_sound, QSTR(69224, "ogre/ham_hit.wav"));
	// self.ad_meleehitsound = ad_GIB_SOUND_HEAVY;
	QSETI(G->self, fld::ad_meleehitsound, 573726, G->ad_GIB_SOUND_HEAVY);
	// precache_sound (self.ad_meleehitsound); // mace hit
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_meleehitsound));
	// self.ad_sight_sound = "ogre/ogwake.wav";
	QSETI(G->self, fld::ad_sight_sound, 573730, QSTR(53628, "ogre/ogwake.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 573734, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 573736, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_WIDE;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 573741, G->AID_PLASMA_);
	}
	// if (self.health < 1) self.health = 200;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 573746, 200.0f);
	}
	// if (self.spawnflags & ad_MON_HOGRE_METAL) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.health = self.health + ad_MON_HOGRE_METUPG;
		QSETF(G->self, fld::health, 573754, E(G->self)->health + G->MG3_BASE_HEALTH_);
		// self.skin = 1;
		QSETF(G->self, fld::skin, 573756, 1.0f);
	}
	// if (self.ad_poisonous) {
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		// ad_precache_poisongibs();   // precache gibs
		qc::ad_precache_poisongibs();
		// self.ad_gibtype = ad_GIBTYPE_POISON; // Poisonous blood trails
		QSETF(G->self, fld::ad_gibtype, 573762, G->MOVETYPE_BOUNCE_);
		// precache_model (ad_MODEL_PROJ_GRENADEGRN);
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_GRENADEGRN);
	}
	// self.ad_gibhealth = -80;
	QSETF(G->self, fld::ad_gibhealth, 573766, -80.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 573768, 0.0f);
	// self.ad_pain_flinch = 30;
	QSETF(G->self, fld::ad_pain_flinch, 573770, 30.0f);
	// self.ad_pain_longanim = ad_TRUE;
	QSETF(G->self, fld::ad_pain_longanim, 573772, G->TRUE_);
	// self.ad_steptype = ad_FS_TYPEMEDIUM;
	QSETF(G->self, fld::ad_steptype, 573774, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// self.ad_attack_explosive = ad_TRUE;   // Has explosive attack
	QSETF(G->self, fld::ad_attack_explosive, 573776, G->TRUE_);
	// self.ad_meleecontact = ad_FALSE;    // Smash contact
	QSETF(G->self, fld::ad_meleecontact, 573778, 0.0f);
	// self.ad_meleerange = ad_MONAI_MELEEBLUNTOGRE; // Blunt mace attack
	QSETF(G->self, fld::ad_meleerange, 573780, G->TOOCLOSE_CHARMER_DISTANCE_);
	// self.ad_deathstring = " was smashed by a Mace Ogre\n";
	QSETI(G->self, fld::ad_deathstring, 573782, QSTR(69233, " was smashed by a Mace Ogre\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 573784, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 573786, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 573788, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 573790, 0.0f);
	// self.ad_th_checkattack = ad_OgreCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 573792, G->ad_OgreCheckAttack);
	// self.ad_th_stand = ad_hogremac_stand1;
	QSETI(G->self, fld::ad_th_stand, 573794, G->ad_hogremac_stand1);
	// self.ad_th_walk = ad_hogremac_walk1;
	QSETI(G->self, fld::ad_th_walk, 573796, G->ad_hogremac_walk1);
	// self.ad_th_run = ad_hogremac_run1;
	QSETI(G->self, fld::ad_th_run, 573798, G->ad_hogremac_run1);
	// self.ad_th_die = ad_hogremac_die;
	QSETI(G->self, fld::ad_th_die, 573800, G->ad_hogremac_die);
	// self.ad_th_melee = ad_hogremac_melee;
	QSETI(G->self, fld::ad_th_melee, 573802, G->ad_hogremac_melee);
	// self.ad_th_missile = ad_hogremac_shoot1;
	QSETI(G->self, fld::ad_th_missile, 573804, G->ad_hogremac_shoot1);
	// self.ad_th_pain = ad_hogremac_pain;
	QSETI(G->self, fld::ad_th_pain, 573806, G->ad_hogremac_pain);
	// self.ad_th_wakeup = ad_hogremac_wakeup1a;
	QSETI(G->self, fld::ad_th_wakeup, 573808, G->ad_hogremac_wakeup1a);
	// if (self.ammo_rockets < 0) self.ammo_rockets = 0;
	if (E(G->self)->ammo_rockets < 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 573813, 0.0f);
		// else if (self.ammo_rockets == 0) self.ammo_rockets = 2;
	}
	else if (E(G->self)->ammo_rockets == 0.0f)
	{
		QSETF(G->self, fld::ammo_rockets, 573819, 2.0f);
	}
	// self.ad_classtype = ad_CT_MONHOGREMAC; // new style hunter ogre
	QSETF(G->self, fld::ad_classtype, 573821, G->VR_RT_GIVEUP_);
	// self.ad_classgroup = ad_CG_OGRE;   // One big happy ogre family!
	QSETF(G->self, fld::ad_classgroup, 573823, G->ad_CG_OGRE);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 573825, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_hogremac_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_stand1 ();
	QCPP_DONEG();
}
void ad_hogremac_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_stand2 ();
	QCPP_DONEG();
}
void ad_hogremac_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_stand3 ();
	QCPP_DONEG();
}
void ad_hogremac_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_stand4 ();
	QCPP_DONEG();
}
void ad_hogremac_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_stand5 ();
	QCPP_DONEG();
}
void ad_hogremac_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_stand6 ();
	QCPP_DONEG();
}
void ad_hogremac_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_stand7 ();
	QCPP_DONEG();
}
void ad_hogremac_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_stand8 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB1 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB2 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB3 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB4 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB5 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB6 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB7 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB8 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB9 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB10 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB11 ();
	QCPP_DONEG();
}
void ad_hogremac_walkB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walkB12 ();
	QCPP_DONEG();
}
void ad_hogremac_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk1 ();
	QCPP_DONEG();
}
void ad_hogremac_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk2 ();
	QCPP_DONEG();
}
void ad_hogremac_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk3 ();
	QCPP_DONEG();
}
void ad_hogremac_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk4 ();
	QCPP_DONEG();
}
void ad_hogremac_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk5 ();
	QCPP_DONEG();
}
void ad_hogremac_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk6 ();
	QCPP_DONEG();
}
void ad_hogremac_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk7 ();
	QCPP_DONEG();
}
void ad_hogremac_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk8 ();
	QCPP_DONEG();
}
void ad_hogremac_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk9 ();
	QCPP_DONEG();
}
void ad_hogremac_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk10 ();
	QCPP_DONEG();
}
void ad_hogremac_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk11 ();
	QCPP_DONEG();
}
void ad_hogremac_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_walk12 ();
	QCPP_DONEG();
}
void ad_hogremac_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_run1 ();
	QCPP_DONEG();
}
void ad_hogremac_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_run2 ();
	QCPP_DONEG();
}
void ad_hogremac_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_run3 ();
	QCPP_DONEG();
}
void ad_hogremac_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_run4 ();
	QCPP_DONEG();
}
void ad_hogremac_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_run5 ();
	QCPP_DONEG();
}
void ad_hogremac_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_run6 ();
	QCPP_DONEG();
}
void ad_hogremac_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_run7 ();
	QCPP_DONEG();
}
void ad_hogremac_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_run8 ();
	QCPP_DONEG();
}
void ad_hogremac_swing1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing1 ();
	QCPP_DONEG();
}
void ad_hogremac_swing2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing2 ();
	QCPP_DONEG();
}
void ad_hogremac_swing3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing3 ();
	QCPP_DONEG();
}
void ad_hogremac_swing4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing4 ();
	QCPP_DONEG();
}
void ad_hogremac_swing5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing5 ();
	QCPP_DONEG();
}
void ad_hogremac_swing6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing6 ();
	QCPP_DONEG();
}
void ad_hogremac_swing7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing7 ();
	QCPP_DONEG();
}
void ad_hogremac_swing8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing8 ();
	QCPP_DONEG();
}
void ad_hogremac_swing9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing9 ();
	QCPP_DONEG();
}
void ad_hogremac_swing10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing10 ();
	QCPP_DONEG();
}
void ad_hogremac_swing11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing11 ();
	QCPP_DONEG();
}
void ad_hogremac_swing12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing12 ();
	QCPP_DONEG();
}
void ad_hogremac_swing13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing13 ();
	QCPP_DONEG();
}
void ad_hogremac_swing14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_swing14 ();
	QCPP_DONEG();
}
void ad_hogremac_smash1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash1 ();
	QCPP_DONEG();
}
void ad_hogremac_smash2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash2 ();
	QCPP_DONEG();
}
void ad_hogremac_smash3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash3 ();
	QCPP_DONEG();
}
void ad_hogremac_smash4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash4 ();
	QCPP_DONEG();
}
void ad_hogremac_smash5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash5 ();
	QCPP_DONEG();
}
void ad_hogremac_smash6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash6 ();
	QCPP_DONEG();
}
void ad_hogremac_smash7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash7 ();
	QCPP_DONEG();
}
void ad_hogremac_smash8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash8 ();
	QCPP_DONEG();
}
void ad_hogremac_smash9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash9 ();
	QCPP_DONEG();
}
void ad_hogremac_smash10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash10 ();
	QCPP_DONEG();
}
void ad_hogremac_smash11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash11 ();
	QCPP_DONEG();
}
void ad_hogremac_smash12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash12 ();
	QCPP_DONEG();
}
void ad_hogremac_smash13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash13 ();
	QCPP_DONEG();
}
void ad_hogremac_smash14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_smash14 ();
	QCPP_DONEG();
}
void ad_hogremac_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_melee ();
	QCPP_DONEG();
}
void ad_hogremac_shoot1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_shoot1 ();
	QCPP_DONEG();
}
void ad_hogremac_shoot2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_shoot2 ();
	QCPP_DONEG();
}
void ad_hogremac_shoot3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_shoot3 ();
	QCPP_DONEG();
}
void ad_hogremac_shoot4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_shoot4 ();
	QCPP_DONEG();
}
void ad_hogremac_shoot5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_shoot5 ();
	QCPP_DONEG();
}
void ad_hogremac_shoot6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_shoot6 ();
	QCPP_DONEG();
}
void ad_hogremac_shoot7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_shoot7 ();
	QCPP_DONEG();
}
void ad_hogremac_painA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painA1 ();
	QCPP_DONEG();
}
void ad_hogremac_painA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painA2 ();
	QCPP_DONEG();
}
void ad_hogremac_painA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painA3 ();
	QCPP_DONEG();
}
void ad_hogremac_painA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painA4 ();
	QCPP_DONEG();
}
void ad_hogremac_painA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painA5 ();
	QCPP_DONEG();
}
void ad_hogremac_painB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB1 ();
	QCPP_DONEG();
}
void ad_hogremac_painB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB2 ();
	QCPP_DONEG();
}
void ad_hogremac_painB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB3 ();
	QCPP_DONEG();
}
void ad_hogremac_painB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB4 ();
	QCPP_DONEG();
}
void ad_hogremac_painB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB5 ();
	QCPP_DONEG();
}
void ad_hogremac_painB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB6 ();
	QCPP_DONEG();
}
void ad_hogremac_painB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB7 ();
	QCPP_DONEG();
}
void ad_hogremac_painB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB8 ();
	QCPP_DONEG();
}
void ad_hogremac_painB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB9 ();
	QCPP_DONEG();
}
void ad_hogremac_painB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB10 ();
	QCPP_DONEG();
}
void ad_hogremac_painB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB11 ();
	QCPP_DONEG();
}
void ad_hogremac_painB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB12 ();
	QCPP_DONEG();
}
void ad_hogremac_painB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painB13 ();
	QCPP_DONEG();
}
void ad_hogremac_painC1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC1 ();
	QCPP_DONEG();
}
void ad_hogremac_painC2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC2 ();
	QCPP_DONEG();
}
void ad_hogremac_painC3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC3 ();
	QCPP_DONEG();
}
void ad_hogremac_painC4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC4 ();
	QCPP_DONEG();
}
void ad_hogremac_painC5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC5 ();
	QCPP_DONEG();
}
void ad_hogremac_painC6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC6 ();
	QCPP_DONEG();
}
void ad_hogremac_painC7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC7 ();
	QCPP_DONEG();
}
void ad_hogremac_painC8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC8 ();
	QCPP_DONEG();
}
void ad_hogremac_painC9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC9 ();
	QCPP_DONEG();
}
void ad_hogremac_painC10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC10 ();
	QCPP_DONEG();
}
void ad_hogremac_painC11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC11 ();
	QCPP_DONEG();
}
void ad_hogremac_painC12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC12 ();
	QCPP_DONEG();
}
void ad_hogremac_painC13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC13 ();
	QCPP_DONEG();
}
void ad_hogremac_painC14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC14 ();
	QCPP_DONEG();
}
void ad_hogremac_painC15 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC15 ();
	QCPP_DONEG();
}
void ad_hogremac_painC16 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC16 ();
	QCPP_DONEG();
}
void ad_hogremac_painC17 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_painC17 ();
	QCPP_DONEG();
}
void ad_hogremac_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_hogremac_dieA1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieA1 ();
	QCPP_DONEG();
}
void ad_hogremac_dieA2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieA2 ();
	QCPP_DONEG();
}
void ad_hogremac_dieA3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieA3 ();
	QCPP_DONEG();
}
void ad_hogremac_dieA4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieA4 ();
	QCPP_DONEG();
}
void ad_hogremac_dieA5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieA5 ();
	QCPP_DONEG();
}
void ad_hogremac_dieA6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieA6 ();
	QCPP_DONEG();
}
void ad_hogremac_dieA7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieA7 ();
	QCPP_DONEG();
}
void ad_hogremac_dieA8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieA8 ();
	QCPP_DONEG();
}
void ad_hogremac_dieA9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieA9 ();
	QCPP_DONEG();
}
void ad_hogremac_dieA10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieA10 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB1 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB2 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB3 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB4 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB5 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB6 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB7 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB8 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB9 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB10 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB11 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB12 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB13 ();
	QCPP_DONEG();
}
void ad_hogremac_dieB14 ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_dieB14 ();
	QCPP_DONEG();
}
void ad_hogremac_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_die ();
	QCPP_DONEG();
}
void ad_hogremac_sound ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_sound (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_hogremac_wakeup1a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_wakeup1a ();
	QCPP_DONEG();
}
void ad_hogremac_wakeup2a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_wakeup2a ();
	QCPP_DONEG();
}
void ad_hogremac_wakeup3a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_wakeup3a ();
	QCPP_DONEG();
}
void ad_hogremac_wakeup4a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_wakeup4a ();
	QCPP_DONEG();
}
void ad_hogremac_wakeup5a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_wakeup5a ();
	QCPP_DONEG();
}
void ad_hogremac_wakeup6a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_wakeup6a ();
	QCPP_DONEG();
}
void ad_hogremac_wakeup7a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_wakeup7a ();
	QCPP_DONEG();
}
void ad_hogremac_wakeup8a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_wakeup8a ();
	QCPP_DONEG();
}
void ad_hogremac_wakeup9a ()
{
	float *const qg = qcvm->globals;
	qc::ad_hogremac_wakeup9a ();
	QCPP_DONEG();
}
void ad_monster_hogremac ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_hogremac ();
	QCPP_DONEG();
}
} // namespace qct
