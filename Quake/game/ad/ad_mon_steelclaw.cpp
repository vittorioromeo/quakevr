// ad_mon_steelclaw.cpp -- the game code of QuakeC's ad/ad_mon_steelclaw.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_steelclaw.h"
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
constexpr int ad_enemydist = 3518;
constexpr int ad_movespeed = 3089;
constexpr int jump_flag = 491;
constexpr int think = 44;
constexpr int touch = 42;
constexpr int count = 527;
constexpr int ad_jumptouch = 3533;
constexpr int nextthink = 46;
constexpr int volume = 540;
constexpr int lefty = 471;
constexpr int ad_attack_speed = 3422;
constexpr int pos2 = 533;
constexpr int ad_attack_elev = 3400;
constexpr int pos1 = 530;
constexpr int velocity = 16;
constexpr int flags = 76;
constexpr int oldorigin = 13;
constexpr int ideal_yaw = 85;
constexpr int ad_pain_finished = 3035;
constexpr int ad_axhitme = 3046;
constexpr int solid = 9;
constexpr int max_health = 79;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib1frame = 3791;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_death_sound = 3497;
constexpr int ad_sight_sound = 3512;
constexpr int movetype = 8;
constexpr int ad_bboxtype = 3202;
constexpr int health = 48;
constexpr int ad_gibhealth = 3231;
constexpr int ad_gibbed = 3232;
constexpr int ad_idlemoreoften = 3506;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_poisonous = 3098;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_blockudeath = 3820;
constexpr int ad_meleeoffset = 3458;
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
constexpr int ad_th_slide = 3386;
constexpr int ad_th_jump = 3390;
constexpr int ad_th_jumpexit = 3391;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classtype = 3226;
constexpr int ad_classgroup = 3227;
constexpr int ad_classmove = 3228;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int vectoangles = 44;
constexpr int makevectors = 2;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_steelclaw.qc:46
void ad_steelc_idle1 ()
{
	QCPP_ENTERF(17354, 2);
	// void() ad_steelc_idle1 =[ $idle1, ad_steelc_idle2] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_steelc_idle2);
	QCPP_CALL(584888, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(584889, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:47
void ad_steelc_idle2 ()
{
	QCPP_ENTERF(17355, 2);
	// void() ad_steelc_idle2 =[ $idle2, ad_steelc_idle3] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_steelc_idle3);
	QCPP_CALL(584892, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:48
void ad_steelc_idle3 ()
{
	QCPP_ENTERF(17356, 2);
	// void() ad_steelc_idle3 =[ $idle3, ad_steelc_idle4] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_steelc_idle4);
	QCPP_CALL(584895, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:49
void ad_steelc_idle4 ()
{
	QCPP_ENTERF(17357, 2);
	// void() ad_steelc_idle4 =[ $idle4, ad_steelc_idle5] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_steelc_idle5);
	QCPP_CALL(584898, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:50
void ad_steelc_idle5 ()
{
	QCPP_ENTERF(17358, 2);
	// void() ad_steelc_idle5 =[ $idle5, ad_steelc_idle6] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_steelc_idle6);
	QCPP_CALL(584901, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:51
void ad_steelc_idle6 ()
{
	QCPP_ENTERF(17359, 2);
	// void() ad_steelc_idle6 =[ $idle6, ad_steelc_idle7] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_steelc_idle7);
	QCPP_CALL(584904, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:52
void ad_steelc_idle7 ()
{
	QCPP_ENTERF(17360, 2);
	// void() ad_steelc_idle7 =[ $idle7, ad_steelc_idle8] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_steelc_idle8);
	QCPP_CALL(584907, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:53
void ad_steelc_idle8 ()
{
	QCPP_ENTERF(17361, 2);
	// void() ad_steelc_idle8 =[ $idle8, ad_steelc_idle9] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_steelc_idle9);
	QCPP_CALL(584910, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:54
void ad_steelc_idle9 ()
{
	QCPP_ENTERF(17362, 2);
	// void() ad_steelc_idle9 =[ $idle9, ad_steelc_idle10] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_steelc_idle10);
	QCPP_CALL(584913, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:55
void ad_steelc_idle10 ()
{
	QCPP_ENTERF(17363, 2);
	// void() ad_steelc_idle10 =[ $idle10, ad_steelc_idle11] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_steelc_idle11);
	QCPP_CALL(584916, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:56
void ad_steelc_idle11 ()
{
	QCPP_ENTERF(17364, 2);
	// void() ad_steelc_idle11 =[ $idle11, ad_steelc_idle12] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_steelc_idle12);
	QCPP_CALL(584919, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:57
void ad_steelc_idle12 ()
{
	QCPP_ENTERF(17365, 2);
	// void() ad_steelc_idle12 =[ $idle12, ad_steelc_idle13] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_steelc_idle13);
	QCPP_CALL(584922, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:58
void ad_steelc_idle13 ()
{
	QCPP_ENTERF(17366, 2);
	// void() ad_steelc_idle13 =[ $idle13, ad_steelc_idle1] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_steelc_idle1);
	QCPP_CALL(584925, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:61
void ad_steelc_walk1 ()
{
	QCPP_ENTERF(17367, 2);
	// void() ad_steelc_walk1 =[ $walk1, ad_steelc_walk2] {ad_monster_idle_sound();ad_ai_walk(4);};
	QCPP_STATE(42.0f, G->ad_steelc_walk2);
	QCPP_CALL(584928, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(584930, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:62
void ad_steelc_walk2 ()
{
	QCPP_ENTERF(17368, 3);
	// void() ad_steelc_walk2 =[ $walk3, ad_steelc_walk3] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(44.0f, G->ad_steelc_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(584934, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(584936, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:63
void ad_steelc_walk3 ()
{
	QCPP_ENTERF(17369, 3);
	// void() ad_steelc_walk3 =[ $walk5, ad_steelc_walk4] {ad_ai_walk(4);};
	QCPP_STATE(46.0f, G->ad_steelc_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(584940, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:64
void ad_steelc_walk4 ()
{
	QCPP_ENTERF(17370, 3);
	// void() ad_steelc_walk4 =[ $walk7, ad_steelc_walk5] {ad_ai_walk(5);};
	QCPP_STATE(48.0f, G->ad_steelc_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(584944, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:65
void ad_steelc_walk5 ()
{
	QCPP_ENTERF(17371, 3);
	// void() ad_steelc_walk5 =[ $walk9, ad_steelc_walk6] {ad_ai_walk(4);};
	QCPP_STATE(50.0f, G->ad_steelc_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(584948, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:66
void ad_steelc_walk6 ()
{
	QCPP_ENTERF(17372, 3);
	// void() ad_steelc_walk6 =[ $walk11, ad_steelc_walk7] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(52.0f, G->ad_steelc_walk7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(584952, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(584954, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:67
void ad_steelc_walk7 ()
{
	QCPP_ENTERF(17373, 3);
	// void() ad_steelc_walk7 =[ $walk13, ad_steelc_walk8] {ad_ai_walk(4);};
	QCPP_STATE(54.0f, G->ad_steelc_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(584958, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:68
void ad_steelc_walk8 ()
{
	QCPP_ENTERF(17374, 3);
	// void() ad_steelc_walk8 =[ $walk15, ad_steelc_walk1] {ad_ai_walk(5);};
	QCPP_STATE(56.0f, G->ad_steelc_walk1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(584962, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:72
void ad_steelc_runpause ()
{
	QCPP_ENTERF(17375, 2);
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
	// if (self.jump_flag < time) self.ad_th_run();
	if (E(G->self)->jump_flag < G->time)
	{
		QCALLD(E(G->self)->ad_th_run);
	}
	// self.ad_enemydist = ad_range_distance(self.enemy, ad_FALSE);
	F(OFS_RETURN) = qc::ad_range_distance(QI(QF(E(G->self)->enemy)), G->cVR_OffHand);
	QSETF(G->self, fld::ad_enemydist, 584979, F(OFS_RETURN));
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) self.ad_th_run();
	if (E(G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		QCALLD(E(G->self)->ad_th_run);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:84
void ad_steelc_runp1 ()
{
	QCPP_ENTERF(17376, 2);
	// void() ad_steelc_runp1 =[ $idle1, ad_steelc_runp2 ] {ad_steelc_runpause();};
	QCPP_STATE(0.0f, G->ad_steelc_runp2);
	QCPP_CALL(584988, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:85
void ad_steelc_runp2 ()
{
	QCPP_ENTERF(17377, 2);
	// void() ad_steelc_runp2 =[ $idle2, ad_steelc_runp3 ] {ad_steelc_runpause();};
	QCPP_STATE(1.0f, G->ad_steelc_runp3);
	QCPP_CALL(584991, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:86
void ad_steelc_runp3 ()
{
	QCPP_ENTERF(17378, 2);
	// void() ad_steelc_runp3 =[ $idle3, ad_steelc_runp4 ] {ad_steelc_runpause();};
	QCPP_STATE(2.0f, G->ad_steelc_runp4);
	QCPP_CALL(584994, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:87
void ad_steelc_runp4 ()
{
	QCPP_ENTERF(17379, 2);
	// void() ad_steelc_runp4 =[ $idle4, ad_steelc_runp5 ] {ad_steelc_runpause();};
	QCPP_STATE(3.0f, G->ad_steelc_runp5);
	QCPP_CALL(584997, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:88
void ad_steelc_runp5 ()
{
	QCPP_ENTERF(17380, 2);
	// void() ad_steelc_runp5 =[ $idle5, ad_steelc_runp6 ] {ad_steelc_runpause();};
	QCPP_STATE(4.0f, G->ad_steelc_runp6);
	QCPP_CALL(585000, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:89
void ad_steelc_runp6 ()
{
	QCPP_ENTERF(17381, 2);
	// void() ad_steelc_runp6 =[ $idle6, ad_steelc_runp7 ] {ad_steelc_runpause();};
	QCPP_STATE(5.0f, G->ad_steelc_runp7);
	QCPP_CALL(585003, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:90
void ad_steelc_runp7 ()
{
	QCPP_ENTERF(17382, 2);
	// void() ad_steelc_runp7 =[ $idle7, ad_steelc_runp8 ] {ad_steelc_runpause();};
	QCPP_STATE(6.0f, G->ad_steelc_runp8);
	QCPP_CALL(585006, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:91
void ad_steelc_runp8 ()
{
	QCPP_ENTERF(17383, 2);
	// void() ad_steelc_runp8 =[ $idle8, ad_steelc_runp9 ] {ad_steelc_runpause();};
	QCPP_STATE(7.0f, G->ad_steelc_runp9);
	QCPP_CALL(585009, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:92
void ad_steelc_runp9 ()
{
	QCPP_ENTERF(17384, 2);
	// void() ad_steelc_runp9 =[ $idle9, ad_steelc_runp10 ] {ad_steelc_runpause();};
	QCPP_STATE(8.0f, G->ad_steelc_runp10);
	QCPP_CALL(585012, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:93
void ad_steelc_runp10 ()
{
	QCPP_ENTERF(17385, 2);
	// void() ad_steelc_runp10 =[ $idle10,ad_steelc_runp11 ] {ad_steelc_runpause();};
	QCPP_STATE(9.0f, G->ad_steelc_runp11);
	QCPP_CALL(585015, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:94
void ad_steelc_runp11 ()
{
	QCPP_ENTERF(17386, 2);
	// void() ad_steelc_runp11 =[ $idle11,ad_steelc_runp12 ] {ad_steelc_runpause();};
	QCPP_STATE(10.0f, G->ad_steelc_runp12);
	QCPP_CALL(585018, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:95
void ad_steelc_runp12 ()
{
	QCPP_ENTERF(17387, 2);
	// void() ad_steelc_runp12 =[ $idle12,ad_steelc_runp13 ] {ad_steelc_runpause();};
	QCPP_STATE(11.0f, G->ad_steelc_runp13);
	QCPP_CALL(585021, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:96
void ad_steelc_runp13 ()
{
	QCPP_ENTERF(17388, 2);
	// void() ad_steelc_runp13 =[ $idle13,ad_steelc_runp1 ] {ad_steelc_runpause();};
	QCPP_STATE(12.0f, G->ad_steelc_runp1);
	QCPP_CALL(585024, 0, qct::ad_steelc_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:100
void ad_steelc_checkpause (float ad_dist)
{
	QCPP_ENTERF(17389, 2);
	int t0, t1;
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
	// self.ad_movespeed = self.ad_movespeed + 1;
	t1 = QCPP_ADDRESS(G->self, fld::ad_movespeed, 585035);
	QCPP_STOREP(t1, QI(E(G->self)->ad_movespeed + 1.0f));
	// ad_ai_run(ad_dist + self.ad_movespeed);
	qc::ad_ai_run(ad_dist + E(G->self)->ad_movespeed);
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) return;
	if (E(G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.ad_movespeed > 7 && random() < 0.2) {
	t0 = QI(E(G->self)->ad_movespeed > 7.0f);
	if (t0)
	{
		t1 = QI(qbi::random() < 0.200000003f);
	}
	if (QF(t0) && QF(t1))
	{
		// self.jump_flag = time + random();
		F(OFS_RETURN) = qbi::random();
		QSETF(G->self, fld::jump_flag, 585053, G->time + F(OFS_RETURN));
		// self.think = ad_steelc_runp1;
		QSETI(G->self, fld::think, 585055, G->ad_steelc_runp1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:120
void ad_steelc_run1 ()
{
	QCPP_ENTERF(17390, 4);
	// void() ad_steelc_run1 =[ $walk1, ad_steelc_run2 ] {self.ad_movespeed = 0; ad_monster_idle_sound();ad_steelc_checkpause(8);};
	QCPP_STATE(42.0f, G->ad_steelc_run2);
	QSETF(G->self, fld::ad_movespeed, 585059, 0.0f);
	qc::ad_monster_idle_sound();
	qc::ad_steelc_checkpause(8.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:121
void ad_steelc_run2 ()
{
	QCPP_ENTERF(17391, 3);
	// void() ad_steelc_run2 =[ $walk3, ad_steelc_run3 ] {ad_monster_footstep(ad_FALSE); ad_steelc_checkpause(6);};
	QCPP_STATE(44.0f, G->ad_steelc_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(585067, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(585069, 1, qct::ad_steelc_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:122
void ad_steelc_run3 ()
{
	QCPP_ENTERF(17392, 3);
	// void() ad_steelc_run3 =[ $walk5, ad_steelc_run4 ] {ad_steelc_checkpause(8);};
	QCPP_STATE(46.0f, G->ad_steelc_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(585073, 1, qct::ad_steelc_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:123
void ad_steelc_run4 ()
{
	QCPP_ENTERF(17393, 3);
	// void() ad_steelc_run4 =[ $walk7, ad_steelc_run5 ] {ad_steelc_checkpause(10);};
	QCPP_STATE(48.0f, G->ad_steelc_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(585077, 1, qct::ad_steelc_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:124
void ad_steelc_run5 ()
{
	QCPP_ENTERF(17394, 3);
	// void() ad_steelc_run5 =[ $walk9, ad_steelc_run6 ] {ad_steelc_checkpause(8);};
	QCPP_STATE(50.0f, G->ad_steelc_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(585081, 1, qct::ad_steelc_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:125
void ad_steelc_run6 ()
{
	QCPP_ENTERF(17395, 3);
	// void() ad_steelc_run6 =[ $walk11, ad_steelc_run7 ] {ad_monster_footstep(ad_FALSE); ad_steelc_checkpause(6);};
	QCPP_STATE(52.0f, G->ad_steelc_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(585085, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(585087, 1, qct::ad_steelc_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:126
void ad_steelc_run7 ()
{
	QCPP_ENTERF(17396, 3);
	// void() ad_steelc_run7 =[ $walk13, ad_steelc_run8 ] {ad_steelc_checkpause(8);};
	QCPP_STATE(54.0f, G->ad_steelc_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(585091, 1, qct::ad_steelc_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:127
void ad_steelc_run8 ()
{
	QCPP_ENTERF(17397, 3);
	// void() ad_steelc_run8 =[ $walk15, ad_steelc_run1 ] {ad_steelc_checkpause(10);};
	QCPP_STATE(56.0f, G->ad_steelc_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(585095, 1, qct::ad_steelc_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:130
void ad_steelc_slide1 ()
{
	QCPP_ENTERF(17398, 3);
	// void() ad_steelc_slide1 =[ $walk1, ad_steelc_slide2 ] {ad_ai_run_slide(6); ad_monster_idle_sound();};
	QCPP_STATE(42.0f, G->ad_steelc_slide2);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(585099, 1, qct::ad_ai_run_slide);
	QCPP_CALL(585100, 0, qct::ad_monster_idle_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:131
void ad_steelc_slide2 ()
{
	QCPP_ENTERF(17399, 3);
	// void() ad_steelc_slide2 =[ $walk3, ad_steelc_slide3 ] {ad_ai_run_slide(4);};
	QCPP_STATE(44.0f, G->ad_steelc_slide3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(585104, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:132
void ad_steelc_slide3 ()
{
	QCPP_ENTERF(17400, 3);
	// void() ad_steelc_slide3 =[ $walk5, ad_steelc_slide4 ] {ad_ai_run_slide(6);};
	QCPP_STATE(46.0f, G->ad_steelc_slide4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(585108, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:133
void ad_steelc_slide4 ()
{
	QCPP_ENTERF(17401, 3);
	// void() ad_steelc_slide4 =[ $walk7, ad_steelc_slide5 ] {ad_ai_run_slide(4);};
	QCPP_STATE(48.0f, G->ad_steelc_slide5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(585112, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:134
void ad_steelc_slide5 ()
{
	QCPP_ENTERF(17402, 3);
	// void() ad_steelc_slide5 =[ $walk9, ad_steelc_slide6 ] {ad_ai_run_slide(6);};
	QCPP_STATE(50.0f, G->ad_steelc_slide6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(585116, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:135
void ad_steelc_slide6 ()
{
	QCPP_ENTERF(17403, 3);
	// void() ad_steelc_slide6 =[ $walk11, ad_steelc_slide7 ] {ad_ai_run_slide(4);};
	QCPP_STATE(52.0f, G->ad_steelc_slide7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(585120, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:136
void ad_steelc_slide7 ()
{
	QCPP_ENTERF(17404, 3);
	// void() ad_steelc_slide7 =[ $walk13, ad_steelc_slide8 ] {ad_ai_run_slide(6);};
	QCPP_STATE(54.0f, G->ad_steelc_slide8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(585124, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:137
void ad_steelc_slide8 ()
{
	QCPP_ENTERF(17405, 3);
	// void() ad_steelc_slide8 =[ $walk15, ad_steelc_run1 ] {ad_ai_run(4);};
	QCPP_STATE(56.0f, G->ad_steelc_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(585128, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:143
void ad_steelc_melee ()
{
	QCPP_ENTERF(17406, 2);
	float ad_ldmg;
	int t0;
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
	// ad_ai_charge(10);         // Get closer for extra bite
	qc::ad_ai_charge(10.0f);
	// ad_ai_damagebreakable(10);       // Damage any breakables
	qc::ad_ai_damagebreakable(10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESTEELCLAW,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc 
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(585147, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.5) sound(self, ad_CHAN_WEAPON, "steelclaw/attackmunch.wav", ad_TRUE, ad_TRUE);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self, G->TRUE_, QSTR(69565, "steelclaw/attackmunch.wav"), G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_WEAPON, "steelclaw/attacktear.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound(G->self, G->TRUE_, QSTR(69566, "steelclaw/attacktear.wav"), G->TRUE_, G->TRUE_);
		// ad_ldmg = (random() + random() + random()) * 3;
	}
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ad_ldmg = QF(t0) * 3.0f;
	// if (ad_ldmg < 1) ad_ldmg = 1;
	if (ad_ldmg < 1.0f)
	{
		ad_ldmg = 1.0f;
	}
	// ad_T_Damage (self.enemy, self, self, ad_ldmg, ad_DAMARMOR);
	qc::ad_T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ad_ldmg, G->TRUE_);
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self, QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:170
void ad_steelc_bite1 ()
{
	QCPP_ENTERF(17407, 2);
	// void() ad_steelc_bite1 = [ $atkup1, ad_steelc_bite2 ] {ad_ai_face();};
	QCPP_STATE(58.0f, G->ad_steelc_bite2);
	QCPP_CALL(585194, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:171
void ad_steelc_bite2 ()
{
	QCPP_ENTERF(17408, 2);
	// void() ad_steelc_bite2 = [ $atkup5, ad_steelc_bite3 ] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_steelc_bite3);
	QCPP_CALL(585197, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:172
void ad_steelc_bite3 ()
{
	QCPP_ENTERF(17409, 2);
	// void() ad_steelc_bite3 = [ $atkup7, ad_steelc_bite4 ] {ad_ai_face();
	QCPP_STATE(64.0f, G->ad_steelc_bite4);
	qc::ad_ai_face();
	// if (!ad_ai_checkmelee(ad_MONAI_MELEESPIDER,ad_FALSE) && self.health > 0)
	if (!qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand) && E(G->self)->health > 0.0f)
	{
		// self.think = ad_steelc_bite9;};
		QSETI(G->self, fld::think, 585210, G->ad_steelc_bite9);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:175
void ad_steelc_bite4 ()
{
	QCPP_ENTERF(17410, 2);
	// void() ad_steelc_bite4 = [ $atkloop1, ad_steelc_bite5 ] {ad_ai_face();};
	QCPP_STATE(70.0f, G->ad_steelc_bite5);
	QCPP_CALL(585214, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:176
void ad_steelc_bite5 ()
{
	QCPP_ENTERF(17411, 2);
	// void() ad_steelc_bite5 = [ $atkloop3, ad_steelc_bite6 ] {ad_ai_face();};
	QCPP_STATE(72.0f, G->ad_steelc_bite6);
	QCPP_CALL(585217, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:177
void ad_steelc_bite6 ()
{
	QCPP_ENTERF(17412, 2);
	// void() ad_steelc_bite6 = [ $atkloop5, ad_steelc_bite7 ] {ad_steelc_melee();};
	QCPP_STATE(74.0f, G->ad_steelc_bite7);
	QCPP_CALL(585220, 0, qct::ad_steelc_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:178
void ad_steelc_bite7 ()
{
	QCPP_ENTERF(17413, 2);
	// void() ad_steelc_bite7 = [ $atkloop7, ad_steelc_bite8 ] {};
	QCPP_STATE(76.0f, G->ad_steelc_bite8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:179
void ad_steelc_bite8 ()
{
	QCPP_ENTERF(17414, 2);
	// void() ad_steelc_bite8 = [ $atkup7, ad_steelc_bite9 ] {};
	QCPP_STATE(64.0f, G->ad_steelc_bite9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:180
void ad_steelc_bite9 ()
{
	QCPP_ENTERF(17415, 2);
	// void() ad_steelc_bite9 = [ $atkup3, ad_steelc_run1 ] {};
	QCPP_STATE(60.0f, G->ad_steelc_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:186
void ad_steelc_JumpTouch ()
{
	QCPP_ENTERF(17416, 3);
	float t0;
	// if (self.health <= 0) return;
	if (E(G->self)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable(20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	QSETI(G->self, fld::touch, 585234, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	QSETF(G->self, fld::count, 585238, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	QSETI(G->self, fld::think, 585241, E(G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	QSETI(G->self, fld::ad_jumptouch, 585243, G->other);
	// if (self.ad_classgroup != other.ad_classgroup && other.takedamage) {
	t0 = E(G->self)->ad_classgroup != E(G->other)->ad_classgroup;
	if (t0 && E(G->other)->takedamage)
	{
		// sound (self, ad_CHAN_VOICE, "steelclaw/jumphit.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69567, "steelclaw/jumphit.wav"), 1.0f, G->TRUE_);
		// ad_BleedDeBuff(other);
		qc::ad_BleedDeBuff(G->other);
		// ad_spawn_touchblood (self, self.enemy, 100);
		qc::ad_spawn_touchblood(G->self, QI(QF(E(G->self)->enemy)), 100.0f);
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
				QSETI(G->self, fld::think, 585275, E(G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	QSETF(G->self, fld::nextthink, 585278, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:215
void ad_steelc_leap1 ()
{
	QCPP_ENTERF(17417, 2);
	float t0;
	// void() ad_steelc_leap1 =[ $jump1, ad_steelc_leap2 ] {ad_ai_face();
	QCPP_STATE(80.0f, G->ad_steelc_leap2);
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPSTEELTIME; // Stop jumping so much
	QSETF(G->self, fld::jump_flag, 585284, G->time + G->TRUE_);
	// if (random() > 0.5) {
	t0 = qbi::random() > 0.5f;
	if (QI(t0))
	{
		// self.volume = 0.5 + (random()*0.5);
		t0 = qbi::random() * 0.5f;
		QSETF(G->self, fld::volume, 585292, 0.5f + t0);
		// if (self.lefty < 1) sound (self, ad_CHAN_VOICE, "steelclaw/jumpattack1.wav", self.volume, ad_ATTN_NORM);
		if (E(G->self)->lefty < 1.0f)
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69568, "steelclaw/jumpattack1.wav"), E(G->self)->volume, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, "steelclaw/jumpattack2.wav", self.volume, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69569, "steelclaw/jumpattack2.wav"), E(G->self)->volume, G->TRUE_);
			// self.lefty = 1 - self.lefty;
		}
		QSETF(G->self, fld::lefty, 585312, 1.0f - E(G->self)->lefty);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:224
void ad_steelc_leap2 ()
{
	QCPP_ENTERF(17418, 2);
	// void() ad_steelc_leap2 =[ $jump3, ad_steelc_leap3 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_steelc_leap3);
	QCPP_CALL(585316, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:225
void ad_steelc_leap3 ()
{
	QCPP_ENTERF(17419, 2);
	float t0;
	glm::vec3 v0;
	// void() ad_steelc_leap3 =[ $jump5, ad_steelc_leap4 ] {ad_ai_face();
	QCPP_STATE(84.0f, G->ad_steelc_leap4);
	qc::ad_ai_face();
	// self.ad_attack_speed = self.ad_jumpdist_x + (random()*self.ad_jumpdist_z);
	t0 = E(G->self)->ad_jumpdist.x;
	F(OFS_RETURN) = qbi::random();
	t0 = t0 + (F(OFS_RETURN) * E(G->self)->ad_jumpdist.z);
	QSETF(G->self, fld::ad_attack_speed, 585325, t0);
	// self.pos2 = self.enemy.origin + '0 0 24';
	v0 = E(E(G->self)->enemy)->origin + glm::vec3(0.0f, 0.0f, 24.0f);
	QSETV3(G->self, fld::pos2, 585330, v0);
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.pos2, self.ad_attack_speed);
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(G->self)->pos2, E(G->self)->ad_attack_speed);
	QSETF(G->self, fld::ad_attack_elev, 585337, F(OFS_RETURN));
	// self.pos1 = vectoangles(self.pos2 - self.origin);
	QBUILTIN(qb::vectoangles, E(G->self)->pos2 - E(G->self)->origin);
	QSETV3(G->self, fld::pos1, 585343, QV(OFS_RETURN));
	// self.pos1_x = -self.ad_attack_elev;
	QSETF(G->self, fld::pos1, 585347, 0.0f - E(G->self)->ad_attack_elev);
	// makevectors (self.pos1);
	QBUILTIN(qb::makevectors, E(G->self)->pos1);
	// self.velocity = v_forward * self.ad_attack_speed;
	v0 = G->v_forward * E(G->self)->ad_attack_speed;
	QSETV3(G->self, fld::velocity, 585353, v0);
	// self.jump_flag = time + ad_MONAI_JUMPSTEELTIME; // Stop jumping so much
	QSETF(G->self, fld::jump_flag, 585356, G->time + G->TRUE_);
	// self.touch = ad_steelc_JumpTouch;
	QSETI(G->self, fld::touch, 585358, G->ad_steelc_JumpTouch);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 585364, t0);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 585367, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:241
void ad_steelc_leap4 ()
{
	QCPP_ENTERF(17420, 2);
	// void() ad_steelc_leap4 =[ $jump7, ad_steelc_leap5 ] {};
	QCPP_STATE(86.0f, G->ad_steelc_leap5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:242
void ad_steelc_leap5 ()
{
	QCPP_ENTERF(17421, 2);
	// void() ad_steelc_leap5 =[ $jump8, ad_steelc_leap6 ] {};
	QCPP_STATE(87.0f, G->ad_steelc_leap6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:243
void ad_steelc_leap6 ()
{
	QCPP_ENTERF(17422, 2);
	// void() ad_steelc_leap6 =[ $jump9, ad_steelc_leap7 ] {};
	QCPP_STATE(88.0f, G->ad_steelc_leap7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:244
void ad_steelc_leap7 ()
{
	QCPP_ENTERF(17423, 3);
	float t0, t1;
	// void() ad_steelc_leap7 =[ $jump10, ad_steelc_leap8 ] {
	QCPP_STATE(89.0f, G->ad_steelc_leap8);
	// if (ad_CheckZeroVector(self.velocity) || self.oldorigin == self.origin) {
	t0 = qc::ad_CheckZeroVector(E(G->self)->velocity);
	t1 = t0 != 0.0f;
	if (!QI(t1))
	{
		t1 = qveq(E(G->self)->oldorigin, E(G->self)->origin);
	}
	if (t0 || t1)
	{
		// self.ideal_yaw = random() * 360; //random jump angle
		t0 = qbi::random() * 360.0f;
		QSETF(G->self, fld::ideal_yaw, 585389, t0);
		// self.think = ad_steelc_leap3;
		QSETI(G->self, fld::think, 585391, G->ad_steelc_leap3);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 585394, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:254
void ad_steelc_leap8 ()
{
	QCPP_ENTERF(17424, 3);
	// void() ad_steelc_leap8 =[ $jump11, ad_steelc_leap9] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(90.0f, G->ad_steelc_leap9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(585399, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:255
void ad_steelc_leap9 ()
{
	QCPP_ENTERF(17425, 3);
	// void() ad_steelc_leap9 =[ $jump13, ad_steelc_leap10] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(92.0f, G->ad_steelc_leap10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(585403, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:256
void ad_steelc_leap10 ()
{
	QCPP_ENTERF(17426, 2);
	// void() ad_steelc_leap10 =[ $jump15, ad_steelc_run1] {ad_ai_resetangles();};
	QCPP_STATE(94.0f, G->ad_steelc_run1);
	QCPP_CALL(585406, 0, qct::ad_ai_resetangles);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:259
void ad_steelc_paind1 ()
{
	QCPP_ENTERF(17427, 2);
	// void() ad_steelc_paind1 =[$paindown1, ad_steelc_paind2] {};
	QCPP_STATE(96.0f, G->ad_steelc_paind2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:260
void ad_steelc_paind2 ()
{
	QCPP_ENTERF(17428, 2);
	// void() ad_steelc_paind2 =[$paindown3, ad_steelc_paind3] {};
	QCPP_STATE(98.0f, G->ad_steelc_paind3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:261
void ad_steelc_paind3 ()
{
	QCPP_ENTERF(17429, 2);
	// void() ad_steelc_paind3 =[$paindown5, ad_steelc_paind4] {};
	QCPP_STATE(100.0f, G->ad_steelc_paind4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:262
void ad_steelc_paind4 ()
{
	QCPP_ENTERF(17430, 2);
	// void() ad_steelc_paind4 =[$paindown7, ad_steelc_paind5] {};
	QCPP_STATE(102.0f, G->ad_steelc_paind5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:263
void ad_steelc_paind5 ()
{
	QCPP_ENTERF(17431, 2);
	// void() ad_steelc_paind5 =[$paindown9, ad_steelc_run1] {};
	QCPP_STATE(104.0f, G->ad_steelc_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:267
void ad_steelc_painu1 ()
{
	QCPP_ENTERF(17432, 2);
	// void() ad_steelc_painu1 =[$painup1, ad_steelc_painu2] {};
	QCPP_STATE(106.0f, G->ad_steelc_painu2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:268
void ad_steelc_painu2 ()
{
	QCPP_ENTERF(17433, 2);
	// void() ad_steelc_painu2 =[$painup3, ad_steelc_painu3] {};
	QCPP_STATE(108.0f, G->ad_steelc_painu3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:269
void ad_steelc_painu3 ()
{
	QCPP_ENTERF(17434, 2);
	// void() ad_steelc_painu3 =[$painup5, ad_steelc_painu4] {};
	QCPP_STATE(110.0f, G->ad_steelc_painu4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:270
void ad_steelc_painu4 ()
{
	QCPP_ENTERF(17435, 2);
	// void() ad_steelc_painu4 =[$painup6, ad_steelc_run1] {};
	QCPP_STATE(111.0f, G->ad_steelc_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:274
void ad_steelc_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(17436, 3);
	float t0;
	int t1;
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// if (random() < 0.5) sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		t0 = qbi::random() < 0.5f;
		if (QI(t0))
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
			// else sound (self, ad_CHAN_VOICE, self.ad_pain_sound2, 1, ad_ATTN_NORM);
		}
		else
		{
			qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound2)), 1.0f, G->TRUE_);
			// self.ad_pain_finished = time + 1;
		}
		t1 = QCPP_ADDRESS(G->self, fld::ad_pain_finished, 585449);
		QCPP_STOREP(t1, QI(G->time + 1.0f));
		// if (self.ad_pain_check == 1 || self.ad_pain_check == 2) {
		t0 = E(G->self)->ad_pain_check == 1.0f;
		if (!QI(t0))
		{
			t1 = QI(E(G->self)->ad_pain_check == 2.0f);
		}
		if (t0 || QF(t1))
		{
			// if (self.ad_pain_check == 2) {
			if (E(G->self)->ad_pain_check == 2.0f)
			{
				// self.ad_pain_finished = time + 0.4;
				t1 = QCPP_ADDRESS(G->self, fld::ad_pain_finished, 585462);
				QCPP_STOREP(t1, QI(G->time + 0.400000006f));
				// self.ad_axhitme = 0;
				QSETF(G->self, fld::ad_axhitme, 585464, 0.0f);
			}
			// if ( self.frame > $atkup8 && self.frame < $atkloop10 ) ad_steelc_painu1();
			t0 = E(G->self)->frame > 65.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->frame < 79.0f);
			}
			if (t0 && QF(t1))
			{
				qc::ad_steelc_painu1();
				// };
				QCPP_LEAVE(); return;
			}
			// else ad_steelc_paind1();
			qc::ad_steelc_paind1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:298
void ad_steelc_die1 ()
{
	QCPP_ENTERF(17437, 2);
	// void() ad_steelc_die1 =[$death1, ad_steelc_die2] {};
	QCPP_STATE(114.0f, G->ad_steelc_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:299
void ad_steelc_die2 ()
{
	QCPP_ENTERF(17438, 2);
	// void() ad_steelc_die2 =[$death3, ad_steelc_die3] {ad_monster_check_gib();};
	QCPP_STATE(116.0f, G->ad_steelc_die3);
	QCPP_CALL(585480, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:300
void ad_steelc_die3 ()
{
	QCPP_ENTERF(17439, 2);
	// void() ad_steelc_die3 =[$death5, ad_steelc_die4] {ad_monster_check_gib();
	QCPP_STATE(118.0f, G->ad_steelc_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 585484, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:302
void ad_steelc_die4 ()
{
	QCPP_ENTERF(17440, 2);
	// void() ad_steelc_die4 =[$death7, ad_steelc_die5] {};
	QCPP_STATE(120.0f, G->ad_steelc_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:303
void ad_steelc_die5 ()
{
	QCPP_ENTERF(17441, 2);
	// void() ad_steelc_die5 =[$death9, ad_steelc_die6] {};
	QCPP_STATE(122.0f, G->ad_steelc_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:304
void ad_steelc_die6 ()
{
	QCPP_ENTERF(17442, 2);
	// void() ad_steelc_die6 =[$death11, ad_steelc_die7] {};
	QCPP_STATE(124.0f, G->ad_steelc_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:305
void ad_steelc_die7 ()
{
	QCPP_ENTERF(17443, 2);
	// void() ad_steelc_die7 =[$death13, ad_steelc_die8] {};
	QCPP_STATE(126.0f, G->ad_steelc_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:306
void ad_steelc_die8 ()
{
	QCPP_ENTERF(17444, 2);
	// void() ad_steelc_die8 =[$death15, ad_steelc_die9] {};
	QCPP_STATE(128.0f, G->ad_steelc_die9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:307
void ad_steelc_die9 ()
{
	QCPP_ENTERF(17445, 2);
	// void() ad_steelc_die9 =[$death17, ad_steelc_die10] {ad_monster_death_postcheck();};
	QCPP_STATE(130.0f, G->ad_steelc_die10);
	QCPP_CALL(585498, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:308
void ad_steelc_die10 ()
{
	QCPP_ENTERF(17446, 2);
	// void() ad_steelc_die10 =[$death19, ad_steelc_die10] {ad_monster_deadbody_check();};
	QCPP_STATE(132.0f, G->ad_steelc_die10);
	QCPP_CALL(585501, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:312
void ad_steelc_die ()
{
	QCPP_ENTERF(17447, 3);
	// self.max_health = ad_MON_NOGIBVELOCITY;
	QSETF(G->self, fld::max_health, 585503, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, self.ad_death_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_death_sound)), 1.0f, G->TRUE_);
		// ad_steelc_die1();
		qc::ad_steelc_die1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_steelclaw.qc:328
void ad_monster_steelclaw ()
{
	QCPP_ENTERF(17448, 1);
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// self.mdl = "progs/mon_steelclaw.mdl";
	QSETI(G->self, fld::mdl, 585520, QSTR(69570, "progs/mon_steelclaw.mdl"));
	// self.ad_headmdl = "progs/h_steelclaw.mdl";  // Front Jaws
	QSETI(G->self, fld::ad_headmdl, 585522, QSTR(69571, "progs/h_steelclaw.mdl"));
	// self.ad_gib1mdl = "progs/gib_steelleg.mdl"; // Single Leg
	QSETI(G->self, fld::ad_gib1mdl, 585524, QSTR(69572, "progs/gib_steelleg.mdl"));
	// self.ad_gib2mdl = "progs/gib_steelbody.mdl"; // Back Body
	QSETI(G->self, fld::ad_gib2mdl, 585526, QSTR(69573, "progs/gib_steelbody.mdl"));
	// precache_model (self.mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
	// precache_model (self.ad_headmdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
	// precache_model (self.ad_gib1mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	// precache_model (self.ad_gib2mdl);
	QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	// self.ad_gib1frame = 9;
	QSETF(G->self, fld::ad_gib1frame, 585536, 9.0f);
	// self.ad_idle_sound = "steelclaw/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 585538, QSTR(69574, "steelclaw/idle1.wav"));
	// self.ad_idle_sound2 = "steelclaw/idle2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 585540, QSTR(69575, "steelclaw/idle2.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// self.ad_pain_sound = "steelclaw/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 585546, QSTR(69576, "steelclaw/pain1.wav"));
	// self.ad_pain_sound2 = "steelclaw/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 585548, QSTR(69577, "steelclaw/pain2.wav"));
	// precache_sound(self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound(self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// self.ad_death_sound = "steelclaw/death1.wav";
	QSETI(G->self, fld::ad_death_sound, 585554, QSTR(69578, "steelclaw/death1.wav"));
	// precache_sound(self.ad_death_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_death_sound));
	// precache_sound("steelclaw/attackmunch.wav");
	QBUILTIN(qb::precache_sound, QSTR(69565, "steelclaw/attackmunch.wav"));
	// precache_sound("steelclaw/attacktear.wav");
	QBUILTIN(qb::precache_sound, QSTR(69566, "steelclaw/attacktear.wav"));
	// precache_sound("steelclaw/jumpattack1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69568, "steelclaw/jumpattack1.wav"));
	// precache_sound("steelclaw/jumpattack2.wav");
	QBUILTIN(qb::precache_sound, QSTR(69569, "steelclaw/jumpattack2.wav"));
	// precache_sound("steelclaw/jumphit.wav");
	QBUILTIN(qb::precache_sound, QSTR(69567, "steelclaw/jumphit.wav"));
	// precache_sound("steelclaw/jumpland.wav");
	QBUILTIN(qb::precache_sound, QSTR(69579, "steelclaw/jumpland.wav"));
	// self.ad_sight_sound = "steelclaw/sight1.wav";
	QSETI(G->self, fld::ad_sight_sound, 585570, QSTR(69580, "steelclaw/sight1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 585574, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 585576, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 585581, G->TRUE_);
	}
	// if (self.health < 1) self.health = 75;
	if (E(G->self)->health < 1.0f)
	{
		QSETF(G->self, fld::health, 585586, 75.0f);
	}
	// self.ad_gibhealth = -20;
	QSETF(G->self, fld::ad_gibhealth, 585588, -20.0f);
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 585590, 0.0f);
	// self.ad_idlemoreoften = ad_TRUE;   // More creepy idle sounds
	QSETF(G->self, fld::ad_idlemoreoften, 585592, G->TRUE_);
	// self.ad_pain_flinch = 10;    // Always flinch
	QSETF(G->self, fld::ad_pain_flinch, 585594, 10.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;
	QSETF(G->self, fld::ad_steptype, 585596, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_poisonous = ad_FALSE;    // Never poisonous
	QSETF(G->self, fld::ad_poisonous, 585598, 0.0f);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 585600, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 585602, G->TRUE_);
	// self.ad_meleeoffset = '24 0 20';  // Bite attack offset
	QSETV3(G->self, fld::ad_meleeoffset, 585604, glm::vec3(24.0f, 0.0f, 20.0f));
	// self.ad_movespeed = 1;     // Can never be a turret
	QSETF(G->self, fld::ad_movespeed, 585606, 1.0f);
	// self.ad_deathstring = " was bled out by a Steelclaw\n";
	QSETI(G->self, fld::ad_deathstring, 585608, QSTR(69581, " was bled out by a Steelclaw\n"));
	// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '650 0 50';
	t0 = qc::ad_CheckZeroVector(E(G->self)->ad_jumpdist) != 0.0f;
	if (QI(t0))
	{
		QSETV3(G->self, fld::ad_jumpdist, 585614, glm::vec3(650.0f, 0.0f, 50.0f));
	}
	// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPSTEELNEAR;
	if (E(G->self)->ad_jumprange.x <= 0.0f)
	{
		QSETF(G->self, fld::ad_jumprange_x, 585619, G->VR_SHOVE_MINSPEED_);
	}
	// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPSTEELFAR;
	if (E(G->self)->ad_jumprange.y <= E(G->self)->ad_jumprange.x)
	{
		QSETF(G->self, fld::ad_jumprange_y, 585625, G->VR_THROW_MISSILE_SPEED_);
	}
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 585627, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 585629, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 585631, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 585633, 0.0f);
	// self.ad_th_checkattack = ad_SteelclawCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 585635, G->ad_SteelclawCheckAttack);
	// self.ad_th_stand = ad_steelc_idle1;
	QSETI(G->self, fld::ad_th_stand, 585637, G->ad_steelc_idle1);
	// self.ad_th_walk = ad_steelc_walk1;
	QSETI(G->self, fld::ad_th_walk, 585639, G->ad_steelc_walk1);
	// self.ad_th_run = ad_steelc_run1;
	QSETI(G->self, fld::ad_th_run, 585641, G->ad_steelc_run1);
	// self.ad_th_melee = ad_steelc_bite1;
	QSETI(G->self, fld::ad_th_melee, 585643, G->ad_steelc_bite1);
	// self.ad_th_slide = ad_steelc_slide1;
	QSETI(G->self, fld::ad_th_slide, 585645, G->ad_steelc_slide1);
	// self.ad_th_jump = ad_steelc_leap1;
	QSETI(G->self, fld::ad_th_jump, 585647, G->ad_steelc_leap1);
	// self.ad_th_jumpexit = ad_steelc_leap9;
	QSETI(G->self, fld::ad_th_jumpexit, 585649, G->ad_steelc_leap9);
	// self.ad_th_pain = ad_steelc_pain;
	QSETI(G->self, fld::ad_th_pain, 585651, G->ad_steelc_pain);
	// self.ad_th_die = ad_steelc_die;
	QSETI(G->self, fld::ad_th_die, 585653, G->ad_steelc_die);
	// self.ad_classtype = ad_CT_MONSTEELCLAW;
	QSETF(G->self, fld::ad_classtype, 585655, G->ad_CT_MONSTEELCLAW);
	// self.ad_classgroup = ad_CG_SPIDER;
	QSETF(G->self, fld::ad_classgroup, 585657, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 585659, G->TRUE_);
	// ad_monster_start();
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_steelc_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle1 ();
	QCPP_DONEG();
}
void ad_steelc_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle2 ();
	QCPP_DONEG();
}
void ad_steelc_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle3 ();
	QCPP_DONEG();
}
void ad_steelc_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle4 ();
	QCPP_DONEG();
}
void ad_steelc_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle5 ();
	QCPP_DONEG();
}
void ad_steelc_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle6 ();
	QCPP_DONEG();
}
void ad_steelc_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle7 ();
	QCPP_DONEG();
}
void ad_steelc_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle8 ();
	QCPP_DONEG();
}
void ad_steelc_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle9 ();
	QCPP_DONEG();
}
void ad_steelc_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle10 ();
	QCPP_DONEG();
}
void ad_steelc_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle11 ();
	QCPP_DONEG();
}
void ad_steelc_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle12 ();
	QCPP_DONEG();
}
void ad_steelc_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_idle13 ();
	QCPP_DONEG();
}
void ad_steelc_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_walk1 ();
	QCPP_DONEG();
}
void ad_steelc_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_walk2 ();
	QCPP_DONEG();
}
void ad_steelc_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_walk3 ();
	QCPP_DONEG();
}
void ad_steelc_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_walk4 ();
	QCPP_DONEG();
}
void ad_steelc_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_walk5 ();
	QCPP_DONEG();
}
void ad_steelc_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_walk6 ();
	QCPP_DONEG();
}
void ad_steelc_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_walk7 ();
	QCPP_DONEG();
}
void ad_steelc_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_walk8 ();
	QCPP_DONEG();
}
void ad_steelc_runpause ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runpause ();
	QCPP_DONEG();
}
void ad_steelc_runp1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp1 ();
	QCPP_DONEG();
}
void ad_steelc_runp2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp2 ();
	QCPP_DONEG();
}
void ad_steelc_runp3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp3 ();
	QCPP_DONEG();
}
void ad_steelc_runp4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp4 ();
	QCPP_DONEG();
}
void ad_steelc_runp5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp5 ();
	QCPP_DONEG();
}
void ad_steelc_runp6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp6 ();
	QCPP_DONEG();
}
void ad_steelc_runp7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp7 ();
	QCPP_DONEG();
}
void ad_steelc_runp8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp8 ();
	QCPP_DONEG();
}
void ad_steelc_runp9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp9 ();
	QCPP_DONEG();
}
void ad_steelc_runp10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp10 ();
	QCPP_DONEG();
}
void ad_steelc_runp11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp11 ();
	QCPP_DONEG();
}
void ad_steelc_runp12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp12 ();
	QCPP_DONEG();
}
void ad_steelc_runp13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_runp13 ();
	QCPP_DONEG();
}
void ad_steelc_checkpause ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_checkpause (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_steelc_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_run1 ();
	QCPP_DONEG();
}
void ad_steelc_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_run2 ();
	QCPP_DONEG();
}
void ad_steelc_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_run3 ();
	QCPP_DONEG();
}
void ad_steelc_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_run4 ();
	QCPP_DONEG();
}
void ad_steelc_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_run5 ();
	QCPP_DONEG();
}
void ad_steelc_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_run6 ();
	QCPP_DONEG();
}
void ad_steelc_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_run7 ();
	QCPP_DONEG();
}
void ad_steelc_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_run8 ();
	QCPP_DONEG();
}
void ad_steelc_slide1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_slide1 ();
	QCPP_DONEG();
}
void ad_steelc_slide2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_slide2 ();
	QCPP_DONEG();
}
void ad_steelc_slide3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_slide3 ();
	QCPP_DONEG();
}
void ad_steelc_slide4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_slide4 ();
	QCPP_DONEG();
}
void ad_steelc_slide5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_slide5 ();
	QCPP_DONEG();
}
void ad_steelc_slide6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_slide6 ();
	QCPP_DONEG();
}
void ad_steelc_slide7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_slide7 ();
	QCPP_DONEG();
}
void ad_steelc_slide8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_slide8 ();
	QCPP_DONEG();
}
void ad_steelc_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_melee ();
	QCPP_DONEG();
}
void ad_steelc_bite1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_bite1 ();
	QCPP_DONEG();
}
void ad_steelc_bite2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_bite2 ();
	QCPP_DONEG();
}
void ad_steelc_bite3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_bite3 ();
	QCPP_DONEG();
}
void ad_steelc_bite4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_bite4 ();
	QCPP_DONEG();
}
void ad_steelc_bite5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_bite5 ();
	QCPP_DONEG();
}
void ad_steelc_bite6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_bite6 ();
	QCPP_DONEG();
}
void ad_steelc_bite7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_bite7 ();
	QCPP_DONEG();
}
void ad_steelc_bite8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_bite8 ();
	QCPP_DONEG();
}
void ad_steelc_bite9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_bite9 ();
	QCPP_DONEG();
}
void ad_steelc_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_JumpTouch ();
	QCPP_DONEG();
}
void ad_steelc_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_leap1 ();
	QCPP_DONEG();
}
void ad_steelc_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_leap2 ();
	QCPP_DONEG();
}
void ad_steelc_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_leap3 ();
	QCPP_DONEG();
}
void ad_steelc_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_leap4 ();
	QCPP_DONEG();
}
void ad_steelc_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_leap5 ();
	QCPP_DONEG();
}
void ad_steelc_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_leap6 ();
	QCPP_DONEG();
}
void ad_steelc_leap7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_leap7 ();
	QCPP_DONEG();
}
void ad_steelc_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_leap8 ();
	QCPP_DONEG();
}
void ad_steelc_leap9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_leap9 ();
	QCPP_DONEG();
}
void ad_steelc_leap10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_leap10 ();
	QCPP_DONEG();
}
void ad_steelc_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_paind1 ();
	QCPP_DONEG();
}
void ad_steelc_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_paind2 ();
	QCPP_DONEG();
}
void ad_steelc_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_paind3 ();
	QCPP_DONEG();
}
void ad_steelc_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_paind4 ();
	QCPP_DONEG();
}
void ad_steelc_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_paind5 ();
	QCPP_DONEG();
}
void ad_steelc_painu1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_painu1 ();
	QCPP_DONEG();
}
void ad_steelc_painu2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_painu2 ();
	QCPP_DONEG();
}
void ad_steelc_painu3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_painu3 ();
	QCPP_DONEG();
}
void ad_steelc_painu4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_painu4 ();
	QCPP_DONEG();
}
void ad_steelc_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_steelc_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die1 ();
	QCPP_DONEG();
}
void ad_steelc_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die2 ();
	QCPP_DONEG();
}
void ad_steelc_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die3 ();
	QCPP_DONEG();
}
void ad_steelc_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die4 ();
	QCPP_DONEG();
}
void ad_steelc_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die5 ();
	QCPP_DONEG();
}
void ad_steelc_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die6 ();
	QCPP_DONEG();
}
void ad_steelc_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die7 ();
	QCPP_DONEG();
}
void ad_steelc_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die8 ();
	QCPP_DONEG();
}
void ad_steelc_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die9 ();
	QCPP_DONEG();
}
void ad_steelc_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die10 ();
	QCPP_DONEG();
}
void ad_steelc_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_steelc_die ();
	QCPP_DONEG();
}
void ad_monster_steelclaw ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_steelclaw ();
	QCPP_DONEG();
}
} // namespace qct
