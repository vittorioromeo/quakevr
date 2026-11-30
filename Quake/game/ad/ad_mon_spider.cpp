// ad_mon_spider.cpp -- the game code of QuakeC's ad/ad_mon_spider.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_spider.h"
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
constexpr int ad_enemydist = 3518;
constexpr int ad_movespeed = 3089;
constexpr int jump_flag = 491;
constexpr int think = 44;
constexpr int effects = 32;
constexpr int ad_attack_elev = 3400;
constexpr int touch = 42;
constexpr int count = 527;
constexpr int ad_jumptouch = 3533;
constexpr int nextthink = 46;
constexpr int velocity = 16;
constexpr int origin_z = 12;
constexpr int flags = 76;
constexpr int oldorigin = 13;
constexpr int ideal_yaw = 85;
constexpr int ad_attack_timer = 3424;
constexpr int solid = 9;
constexpr int movetype = 8;
constexpr int view_ofs = 62;
constexpr int view_ofs_z = 64;
constexpr int ad_th_stand = 3023;
constexpr int ad_th_walk = 3024;
constexpr int ad_th_run = 3025;
constexpr int ad_th_slide = 3386;
constexpr int ad_th_melee = 3027;
constexpr int ad_th_missile = 3026;
constexpr int ad_th_jump = 3390;
constexpr int spawnflags = 89;
constexpr int ad_classmove = 3228;
constexpr int ad_pain_finished = 3035;
constexpr int angles_y = 20;
constexpr int health = 48;
constexpr int ad_th_jumpexit = 3391;
constexpr int lefty = 471;
constexpr int ad_axhitme = 3046;
constexpr int max_health = 79;
constexpr int ad_gibondeath = 3777;
constexpr int mdl = 496;
constexpr int ad_headmdl = 3242;
constexpr int ad_gib1mdl = 3781;
constexpr int ad_gib2mdl = 3782;
constexpr int ad_gib1frame = 3791;
constexpr int ad_idle_sound = 3507;
constexpr int ad_idle_sound2 = 3508;
constexpr int ad_idle_soundcom = 3509;
constexpr int ad_idle_soundcom2 = 3510;
constexpr int ad_pain_sound = 3495;
constexpr int ad_pain_sound2 = 3496;
constexpr int ad_sight_sound = 3512;
constexpr int ad_classtype = 3226;
constexpr int ad_bboxtype = 3202;
constexpr int ad_gibbed = 3232;
constexpr int ad_pain_flinch = 3489;
constexpr int ad_steptype = 3559;
constexpr int ad_pain_longanim = 3490;
constexpr int ad_blockudeath = 3820;
constexpr int ad_meleeoffset = 3458;
constexpr int ad_attack_offset = 3428;
constexpr int ad_deathstring = 3500;
constexpr int ad_resist_nails = 3622;
constexpr int ad_resist_shells = 3621;
constexpr int ad_resist_cells = 3624;
constexpr int ad_resist_rockets = 3623;
constexpr int ad_th_checkattack = 3385;
constexpr int ad_th_pain = 3028;
constexpr int ad_th_die = 3029;
constexpr int ad_classgroup = 3227;
constexpr int ad_gibhealth = 3231;
constexpr int ad_poisonous = 3098;
constexpr int ad_jumpdist = 3537;
constexpr int ad_jumprange_x = 3540;
constexpr int ad_jumprange_y = 3541;
constexpr int classname = 28;
constexpr int owner = 95;
constexpr int enemy = 75;
constexpr int ad_minion_active = 3581;
constexpr int ad_bodyfadeaway = 3132;
} // namespace fld
namespace qb
{
constexpr int makevectors = 2;
constexpr int vectoangles = 44;
constexpr int checkbottom = 35;
constexpr int setorigin = 3;
constexpr int setsize = 5;
constexpr int pointcontents = 36;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
constexpr int spawn = 13;
} // namespace qb
} // namespace

namespace qc
{

// ad/ad_mon_spider.qc:46
void ad_spider_idle1 ()
{
	QCPP_ENTERF(17207, 2);
	// void() ad_spider_idle1 =[ $idle1, ad_spider_idle2] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_spider_idle2);
	QCPP_CALL(583513, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(583514, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:47
void ad_spider_idle2 ()
{
	QCPP_ENTERF(17208, 2);
	// void() ad_spider_idle2 =[ $idle2, ad_spider_idle3] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_spider_idle3);
	QCPP_CALL(583517, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:48
void ad_spider_idle3 ()
{
	QCPP_ENTERF(17209, 2);
	// void() ad_spider_idle3 =[ $idle3, ad_spider_idle4] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_spider_idle4);
	QCPP_CALL(583520, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:49
void ad_spider_idle4 ()
{
	QCPP_ENTERF(17210, 2);
	// void() ad_spider_idle4 =[ $idle4, ad_spider_idle5] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_spider_idle5);
	QCPP_CALL(583523, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:50
void ad_spider_idle5 ()
{
	QCPP_ENTERF(17211, 2);
	// void() ad_spider_idle5 =[ $idle5, ad_spider_idle6] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_spider_idle6);
	QCPP_CALL(583526, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:51
void ad_spider_idle6 ()
{
	QCPP_ENTERF(17212, 2);
	// void() ad_spider_idle6 =[ $idle6, ad_spider_idle7] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_spider_idle7);
	QCPP_CALL(583529, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:52
void ad_spider_idle7 ()
{
	QCPP_ENTERF(17213, 2);
	// void() ad_spider_idle7 =[ $idle7, ad_spider_idle8] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_spider_idle8);
	QCPP_CALL(583532, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:53
void ad_spider_idle8 ()
{
	QCPP_ENTERF(17214, 2);
	// void() ad_spider_idle8 =[ $idle8, ad_spider_idle9] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_spider_idle9);
	QCPP_CALL(583535, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:54
void ad_spider_idle9 ()
{
	QCPP_ENTERF(17215, 2);
	// void() ad_spider_idle9 =[ $idle9, ad_spider_idle10] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_spider_idle10);
	QCPP_CALL(583538, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:55
void ad_spider_idle10 ()
{
	QCPP_ENTERF(17216, 2);
	// void() ad_spider_idle10 =[ $idle10, ad_spider_idle11] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_spider_idle11);
	QCPP_CALL(583541, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:56
void ad_spider_idle11 ()
{
	QCPP_ENTERF(17217, 2);
	// void() ad_spider_idle11 =[ $idle11, ad_spider_idle12] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_spider_idle12);
	QCPP_CALL(583544, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:57
void ad_spider_idle12 ()
{
	QCPP_ENTERF(17218, 2);
	// void() ad_spider_idle12 =[ $idle12, ad_spider_idle13] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_spider_idle13);
	QCPP_CALL(583547, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:58
void ad_spider_idle13 ()
{
	QCPP_ENTERF(17219, 2);
	// void() ad_spider_idle13 =[ $idle13, ad_spider_idle1] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_spider_idle1);
	QCPP_CALL(583550, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:61
void ad_spider_walk1 ()
{
	QCPP_ENTERF(17220, 2);
	// void() ad_spider_walk1 =[ $walk1, ad_spider_walk2] {ad_monster_idle_sound();ad_ai_walk(4);};
	QCPP_STATE(42.0f, G->ad_spider_walk2);
	QCPP_CALL(583553, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(583555, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:62
void ad_spider_walk2 ()
{
	QCPP_ENTERF(17221, 3);
	// void() ad_spider_walk2 =[ $walk3, ad_spider_walk3] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(44.0f, G->ad_spider_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(583559, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(583561, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:63
void ad_spider_walk3 ()
{
	QCPP_ENTERF(17222, 3);
	// void() ad_spider_walk3 =[ $walk5, ad_spider_walk4] {ad_ai_walk(4);};
	QCPP_STATE(46.0f, G->ad_spider_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(583565, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:64
void ad_spider_walk4 ()
{
	QCPP_ENTERF(17223, 3);
	// void() ad_spider_walk4 =[ $walk7, ad_spider_walk5] {ad_ai_walk(5);};
	QCPP_STATE(48.0f, G->ad_spider_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(583569, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:65
void ad_spider_walk5 ()
{
	QCPP_ENTERF(17224, 3);
	// void() ad_spider_walk5 =[ $walk9, ad_spider_walk6] {ad_ai_walk(4);};
	QCPP_STATE(50.0f, G->ad_spider_walk6);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(583573, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:66
void ad_spider_walk6 ()
{
	QCPP_ENTERF(17225, 3);
	// void() ad_spider_walk6 =[ $walk11, ad_spider_walk7] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(52.0f, G->ad_spider_walk7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(583577, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(583579, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:67
void ad_spider_walk7 ()
{
	QCPP_ENTERF(17226, 3);
	// void() ad_spider_walk7 =[ $walk13, ad_spider_walk8] {ad_ai_walk(4);};
	QCPP_STATE(54.0f, G->ad_spider_walk8);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(583583, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:68
void ad_spider_walk8 ()
{
	QCPP_ENTERF(17227, 3);
	// void() ad_spider_walk8 =[ $walk15, ad_spider_walk1] {ad_ai_walk(5);};
	QCPP_STATE(56.0f, G->ad_spider_walk1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(583587, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:72
void ad_spider_runpause ()
{
	QCPP_ENTERF(17228, 2);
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
	QSETF(G->self, fld::ad_enemydist, 583604, F(OFS_RETURN));
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) self.ad_th_run();
	if (E(G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		QCALLD(E(G->self)->ad_th_run);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:84
void ad_spider_runp1 ()
{
	QCPP_ENTERF(17229, 2);
	// void() ad_spider_runp1 =[ $idle1, ad_spider_runp2 ] {ad_spider_runpause();};
	QCPP_STATE(0.0f, G->ad_spider_runp2);
	QCPP_CALL(583613, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:85
void ad_spider_runp2 ()
{
	QCPP_ENTERF(17230, 2);
	// void() ad_spider_runp2 =[ $idle2, ad_spider_runp3 ] {ad_spider_runpause();};
	QCPP_STATE(1.0f, G->ad_spider_runp3);
	QCPP_CALL(583616, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:86
void ad_spider_runp3 ()
{
	QCPP_ENTERF(17231, 2);
	// void() ad_spider_runp3 =[ $idle3, ad_spider_runp4 ] {ad_spider_runpause();};
	QCPP_STATE(2.0f, G->ad_spider_runp4);
	QCPP_CALL(583619, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:87
void ad_spider_runp4 ()
{
	QCPP_ENTERF(17232, 2);
	// void() ad_spider_runp4 =[ $idle4, ad_spider_runp5 ] {ad_spider_runpause();};
	QCPP_STATE(3.0f, G->ad_spider_runp5);
	QCPP_CALL(583622, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:88
void ad_spider_runp5 ()
{
	QCPP_ENTERF(17233, 2);
	// void() ad_spider_runp5 =[ $idle5, ad_spider_runp6 ] {ad_spider_runpause();};
	QCPP_STATE(4.0f, G->ad_spider_runp6);
	QCPP_CALL(583625, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:89
void ad_spider_runp6 ()
{
	QCPP_ENTERF(17234, 2);
	// void() ad_spider_runp6 =[ $idle6, ad_spider_runp7 ] {ad_spider_runpause();};
	QCPP_STATE(5.0f, G->ad_spider_runp7);
	QCPP_CALL(583628, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:90
void ad_spider_runp7 ()
{
	QCPP_ENTERF(17235, 2);
	// void() ad_spider_runp7 =[ $idle7, ad_spider_runp8 ] {ad_spider_runpause();};
	QCPP_STATE(6.0f, G->ad_spider_runp8);
	QCPP_CALL(583631, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:91
void ad_spider_runp8 ()
{
	QCPP_ENTERF(17236, 2);
	// void() ad_spider_runp8 =[ $idle8, ad_spider_runp9 ] {ad_spider_runpause();};
	QCPP_STATE(7.0f, G->ad_spider_runp9);
	QCPP_CALL(583634, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:92
void ad_spider_runp9 ()
{
	QCPP_ENTERF(17237, 2);
	// void() ad_spider_runp9 =[ $idle9, ad_spider_runp10 ] {ad_spider_runpause();};
	QCPP_STATE(8.0f, G->ad_spider_runp10);
	QCPP_CALL(583637, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:93
void ad_spider_runp10 ()
{
	QCPP_ENTERF(17238, 2);
	// void() ad_spider_runp10 =[ $idle10,ad_spider_runp11 ] {ad_spider_runpause();};
	QCPP_STATE(9.0f, G->ad_spider_runp11);
	QCPP_CALL(583640, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:94
void ad_spider_runp11 ()
{
	QCPP_ENTERF(17239, 2);
	// void() ad_spider_runp11 =[ $idle11,ad_spider_runp12 ] {ad_spider_runpause();};
	QCPP_STATE(10.0f, G->ad_spider_runp12);
	QCPP_CALL(583643, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:95
void ad_spider_runp12 ()
{
	QCPP_ENTERF(17240, 2);
	// void() ad_spider_runp12 =[ $idle12,ad_spider_runp13 ] {ad_spider_runpause();};
	QCPP_STATE(11.0f, G->ad_spider_runp13);
	QCPP_CALL(583646, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:96
void ad_spider_runp13 ()
{
	QCPP_ENTERF(17241, 2);
	// void() ad_spider_runp13 =[ $idle13,ad_spider_runp1 ] {ad_spider_runpause();};
	QCPP_STATE(12.0f, G->ad_spider_runp1);
	QCPP_CALL(583649, 0, qct::ad_spider_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:100
void ad_spider_checkpause (float ad_dist)
{
	QCPP_ENTERF(17242, 2);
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
	t1 = QCPP_ADDRESS(G->self, fld::ad_movespeed, 583660);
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
		QSETF(G->self, fld::jump_flag, 583678, G->time + F(OFS_RETURN));
		// self.think = ad_spider_runp1;
		QSETI(G->self, fld::think, 583680, G->ad_spider_runp1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:120
void ad_spider_run1 ()
{
	QCPP_ENTERF(17243, 4);
	// void() ad_spider_run1 =[ $walk1, ad_spider_run2 ] {self.ad_movespeed = 0; ad_monster_idle_sound();ad_spider_checkpause(8);};
	QCPP_STATE(42.0f, G->ad_spider_run2);
	QSETF(G->self, fld::ad_movespeed, 583684, 0.0f);
	qc::ad_monster_idle_sound();
	qc::ad_spider_checkpause(8.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:121
void ad_spider_run2 ()
{
	QCPP_ENTERF(17244, 3);
	// void() ad_spider_run2 =[ $walk3, ad_spider_run3 ] {ad_monster_footstep(ad_FALSE); ad_spider_checkpause(6);};
	QCPP_STATE(44.0f, G->ad_spider_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(583692, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(583694, 1, qct::ad_spider_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:122
void ad_spider_run3 ()
{
	QCPP_ENTERF(17245, 3);
	// void() ad_spider_run3 =[ $walk5, ad_spider_run4 ] {ad_spider_checkpause(8);};
	QCPP_STATE(46.0f, G->ad_spider_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(583698, 1, qct::ad_spider_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:123
void ad_spider_run4 ()
{
	QCPP_ENTERF(17246, 3);
	// void() ad_spider_run4 =[ $walk7, ad_spider_run5 ] {ad_spider_checkpause(10);};
	QCPP_STATE(48.0f, G->ad_spider_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(583702, 1, qct::ad_spider_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:124
void ad_spider_run5 ()
{
	QCPP_ENTERF(17247, 3);
	// void() ad_spider_run5 =[ $walk9, ad_spider_run6 ] {ad_spider_checkpause(8);};
	QCPP_STATE(50.0f, G->ad_spider_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(583706, 1, qct::ad_spider_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:125
void ad_spider_run6 ()
{
	QCPP_ENTERF(17248, 3);
	// void() ad_spider_run6 =[ $walk11, ad_spider_run7 ] {ad_monster_footstep(ad_FALSE); ad_spider_checkpause(6);};
	QCPP_STATE(52.0f, G->ad_spider_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(583710, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(583712, 1, qct::ad_spider_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:126
void ad_spider_run7 ()
{
	QCPP_ENTERF(17249, 3);
	// void() ad_spider_run7 =[ $walk13, ad_spider_run8 ] {ad_spider_checkpause(8);};
	QCPP_STATE(54.0f, G->ad_spider_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(583716, 1, qct::ad_spider_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:127
void ad_spider_run8 ()
{
	QCPP_ENTERF(17250, 3);
	// void() ad_spider_run8 =[ $walk15, ad_spider_run1 ] {ad_spider_checkpause(10);};
	QCPP_STATE(56.0f, G->ad_spider_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(583720, 1, qct::ad_spider_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:130
void ad_spider_slide1 ()
{
	QCPP_ENTERF(17251, 3);
	// void() ad_spider_slide1 =[ $walk1, ad_spider_slide2 ] {ad_ai_run_slide(6); ad_monster_idle_sound();};
	QCPP_STATE(42.0f, G->ad_spider_slide2);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(583724, 1, qct::ad_ai_run_slide);
	QCPP_CALL(583725, 0, qct::ad_monster_idle_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:131
void ad_spider_slide2 ()
{
	QCPP_ENTERF(17252, 3);
	// void() ad_spider_slide2 =[ $walk3, ad_spider_slide3 ] {ad_ai_run_slide(4);};
	QCPP_STATE(44.0f, G->ad_spider_slide3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(583729, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:132
void ad_spider_slide3 ()
{
	QCPP_ENTERF(17253, 3);
	// void() ad_spider_slide3 =[ $walk5, ad_spider_slide4 ] {ad_ai_run_slide(6);};
	QCPP_STATE(46.0f, G->ad_spider_slide4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(583733, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:133
void ad_spider_slide4 ()
{
	QCPP_ENTERF(17254, 3);
	// void() ad_spider_slide4 =[ $walk7, ad_spider_slide5 ] {ad_ai_run_slide(4);};
	QCPP_STATE(48.0f, G->ad_spider_slide5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(583737, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:134
void ad_spider_slide5 ()
{
	QCPP_ENTERF(17255, 3);
	// void() ad_spider_slide5 =[ $walk9, ad_spider_slide6 ] {ad_ai_run_slide(6);};
	QCPP_STATE(50.0f, G->ad_spider_slide6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(583741, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:135
void ad_spider_slide6 ()
{
	QCPP_ENTERF(17256, 3);
	// void() ad_spider_slide6 =[ $walk11, ad_spider_slide7 ] {ad_ai_run_slide(4);};
	QCPP_STATE(52.0f, G->ad_spider_slide7);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(583745, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:136
void ad_spider_slide7 ()
{
	QCPP_ENTERF(17257, 3);
	// void() ad_spider_slide7 =[ $walk13, ad_spider_slide8 ] {ad_ai_run_slide(6);};
	QCPP_STATE(54.0f, G->ad_spider_slide8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(583749, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:137
void ad_spider_slide8 ()
{
	QCPP_ENTERF(17258, 3);
	// void() ad_spider_slide8 =[ $walk15, ad_spider_run1 ] {ad_ai_run(4);};
	QCPP_STATE(56.0f, G->ad_spider_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(583753, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:143
void ad_spider_spitacid (float ad_sideang)
{
	QCPP_ENTERF(17259, 2);
	glm::vec3 ad_org, ad_ang, ad_dir, ad_avel, v0;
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
	QSETF(G->self, fld::effects, 583764, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// if (ad_sideang < 0) sound (self, ad_CHAN_WEAPON, self.ad_idle_sound2, 1, ad_ATTN_NORM);
	if (ad_sideang < 0.0f)
	{
		qc::sound(G->self, G->TRUE_, QI(QF(E(G->self)->ad_idle_sound2)), 1.0f, G->TRUE_);
	}
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// ad_org = self.origin + ad_attack_vector(self.ad_attack_offset);
	v0 = E(G->self)->origin;
	ad_org = v0 + qc::ad_attack_vector(E(G->self)->ad_attack_offset);
	// ad_ang = vectoangles(self.enemy.origin - ad_org);
	ad_ang = QBUILTINV(qb::vectoangles, E(E(G->self)->enemy)->origin - ad_org);
	// ad_ang_x = -self.ad_attack_elev; // Negative = upwards angle
	ad_ang.x = 0.0f - E(G->self)->ad_attack_elev;
	// makevectors (ad_ang);
	QBUILTIN(qb::makevectors, ad_ang);
	// ad_dir = (v_forward + v_right * ad_sideang) * ad_SPEED_SPIDER;
	ad_dir = (G->v_forward + (G->v_right * ad_sideang)) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_SPID);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_SPID);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:168
void ad_spider_spit1 ()
{
	QCPP_ENTERF(17260, 2);
	// void() ad_spider_spit1 =[ $atkup1,  ad_spider_spit2 ] {ad_ai_face();};
	QCPP_STATE(58.0f, G->ad_spider_spit2);
	QCPP_CALL(583804, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:169
void ad_spider_spit2 ()
{
	QCPP_ENTERF(17261, 2);
	// void() ad_spider_spit2 =[ $atkup5,  ad_spider_spit3 ] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_spider_spit3);
	QCPP_CALL(583807, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:170
void ad_spider_spit3 ()
{
	QCPP_ENTERF(17262, 2);
	// void() ad_spider_spit3 =[ $atkup7,  ad_spider_spit4 ] {ad_ai_face();};
	QCPP_STATE(64.0f, G->ad_spider_spit4);
	QCPP_CALL(583810, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:171
void ad_spider_spit4 ()
{
	QCPP_ENTERF(17263, 2);
	// void() ad_spider_spit4 =[ $atkup9,  ad_spider_spit5 ] {ad_ai_face();};
	QCPP_STATE(66.0f, G->ad_spider_spit5);
	QCPP_CALL(583813, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:172
void ad_spider_spit5 ()
{
	QCPP_ENTERF(17264, 2);
	// void() ad_spider_spit5 =[ $atkup11,  ad_spider_spit6 ] {ad_ai_face();
	QCPP_STATE(68.0f, G->ad_spider_spit6);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_SPIDER); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	QSETF(G->self, fld::ad_attack_elev, 583823, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:174
void ad_spider_spit6 ()
{
	QCPP_ENTERF(17265, 2);
	// void() ad_spider_spit6 =[ $atkloop1,  ad_spider_spit7 ] {ad_ai_face();
	QCPP_STATE(70.0f, G->ad_spider_spit7);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_SPIDER); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	QSETF(G->self, fld::ad_attack_elev, 583834, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:176
void ad_spider_spit7 ()
{
	QCPP_ENTERF(17266, 2);
	// void() ad_spider_spit7 =[ $atkloop3,  ad_spider_spit8 ] {ad_ai_face();
	QCPP_STATE(72.0f, G->ad_spider_spit8);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_SPIDER); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	QSETF(G->self, fld::ad_attack_elev, 583845, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:178
void ad_spider_spit8 ()
{
	QCPP_ENTERF(17267, 4);
	bool t0;
	// void() ad_spider_spit8 = [ $atkloop5,  ad_spider_spit9 ] {
	QCPP_STATE(74.0f, G->ad_spider_spit9);
	// if (VR_AimCone_Wait(ad_spider_spit8, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_spider_spit8, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_spider_spitacid(-0.1);};
	qc::ad_spider_spitacid(-0.100000001f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:181
void ad_spider_spit9 ()
{
	QCPP_ENTERF(17268, 3);
	// void() ad_spider_spit9 = [ $atkloop7,  ad_spider_spit10 ] {ad_spider_spitacid(0);};
	QCPP_STATE(76.0f, G->ad_spider_spit10);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(583860, 1, qct::ad_spider_spitacid);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:182
void ad_spider_spit10 ()
{
	QCPP_ENTERF(17269, 3);
	// void() ad_spider_spit10 =[ $atkloop9,  ad_spider_spit11 ] {ad_spider_spitacid(0.1);};
	QCPP_STATE(78.0f, G->ad_spider_spit11);
	F(OFS_PARM0) = 0.100000001f;
	QCPP_CALL(583864, 1, qct::ad_spider_spitacid);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:183
void ad_spider_spit11 ()
{
	QCPP_ENTERF(17270, 2);
	// void() ad_spider_spit11 =[ $atkup7,  ad_spider_spit12] {};
	QCPP_STATE(64.0f, G->ad_spider_spit12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:184
void ad_spider_spit12 ()
{
	QCPP_ENTERF(17271, 2);
	// void() ad_spider_spit12 =[ $atkup5,  ad_spider_run1 ] {};
	QCPP_STATE(62.0f, G->ad_spider_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:190
void ad_spider_melee ()
{
	QCPP_ENTERF(17272, 2);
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
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEESPIDER,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc VR_
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(583887, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.5) sound(self, ad_CHAN_WEAPON, "spider/attackmunch.wav", ad_TRUE, ad_TRUE);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self, G->TRUE_, QSTR(69542, "spider/attackmunch.wav"), G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_WEAPON, "spider/attacktear.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound(G->self, G->TRUE_, QSTR(69543, "spider/attacktear.wav"), G->TRUE_, G->TRUE_);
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
	// if (self.ad_poisonous) ad_PoisonDeBuff(self.enemy);
	if (E(G->self)->ad_poisonous != 0.0f)
	{
		qc::ad_PoisonDeBuff(QI(QF(E(G->self)->enemy)));
	}
	// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
	qc::ad_spawn_touchblood(G->self, QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:219
void ad_spider_bite1 ()
{
	QCPP_ENTERF(17273, 2);
	// void() ad_spider_bite1 = [ $atkup1, ad_spider_bite2 ] {ad_ai_face();};
	QCPP_STATE(58.0f, G->ad_spider_bite2);
	QCPP_CALL(583939, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:220
void ad_spider_bite2 ()
{
	QCPP_ENTERF(17274, 2);
	// void() ad_spider_bite2 = [ $atkup5, ad_spider_bite3 ] {ad_ai_face();};
	QCPP_STATE(62.0f, G->ad_spider_bite3);
	QCPP_CALL(583942, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:221
void ad_spider_bite3 ()
{
	QCPP_ENTERF(17275, 2);
	// void() ad_spider_bite3 = [ $atkup7, ad_spider_bite4 ] {ad_ai_face();};
	QCPP_STATE(64.0f, G->ad_spider_bite4);
	QCPP_CALL(583945, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:222
void ad_spider_bite4 ()
{
	QCPP_ENTERF(17276, 2);
	// void() ad_spider_bite4 = [ $atkup9, ad_spider_bite5 ] {ad_ai_face();};
	QCPP_STATE(66.0f, G->ad_spider_bite5);
	QCPP_CALL(583948, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:223
void ad_spider_bite5 ()
{
	QCPP_ENTERF(17277, 2);
	// void() ad_spider_bite5 = [ $atkup11, ad_spider_bite6 ] {ad_ai_face();};
	QCPP_STATE(68.0f, G->ad_spider_bite6);
	QCPP_CALL(583951, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:225
void ad_spider_bite6 ()
{
	QCPP_ENTERF(17278, 2);
	// void() ad_spider_bite6 = [ $atkloop1, ad_spider_bite7 ] {ad_ai_face();};
	QCPP_STATE(70.0f, G->ad_spider_bite7);
	QCPP_CALL(583954, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:226
void ad_spider_bite7 ()
{
	QCPP_ENTERF(17279, 2);
	// void() ad_spider_bite7=[ $atkloop3, ad_spider_bite8 ] {ad_ai_face();};
	QCPP_STATE(72.0f, G->ad_spider_bite8);
	QCPP_CALL(583957, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:227
void ad_spider_bite8 ()
{
	QCPP_ENTERF(17280, 2);
	// void() ad_spider_bite8 = [ $atkloop5, ad_spider_bite9 ] {ad_spider_melee();};
	QCPP_STATE(74.0f, G->ad_spider_bite9);
	QCPP_CALL(583960, 0, qct::ad_spider_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:228
void ad_spider_bite9 ()
{
	QCPP_ENTERF(17281, 2);
	// void() ad_spider_bite9 = [ $atkloop7, ad_spider_bite10 ] {};
	QCPP_STATE(76.0f, G->ad_spider_bite10);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:229
void ad_spider_bite10 ()
{
	QCPP_ENTERF(17282, 4);
	float t0, t1;
	// void() ad_spider_bite10 = [ $atkloop9, ad_spider_bite11 ] {
	QCPP_STATE(78.0f, G->ad_spider_bite11);
	// if (ad_ai_checkmelee(ad_MONAI_MELEESPIDER,ad_FALSE) && self.enemy.health > 0 && self.health > 0)
	t0 = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(E(G->self)->enemy)->health > 0.0f;
	}
	if ((t0 && t1) && E(G->self)->health > 0.0f)
	{
		// self.think = ad_spider_bite6;};
		QSETI(G->self, fld::think, 583980, G->ad_spider_bite6);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:233
void ad_spider_bite11 ()
{
	QCPP_ENTERF(17283, 2);
	// void() ad_spider_bite11 = [ $atkup7, ad_spider_bite12 ] {};
	QCPP_STATE(64.0f, G->ad_spider_bite12);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:234
void ad_spider_bite12 ()
{
	QCPP_ENTERF(17284, 2);
	// void() ad_spider_bite12 = [ $atkup5, ad_spider_run1 ] {};
	QCPP_STATE(62.0f, G->ad_spider_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:240
void ad_Spider_JumpTouch ()
{
	QCPP_ENTERF(17285, 3);
	float ad_ldmg, t0;
	// if (self.health <= 0) return;
	if (E(G->self)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable(20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	QSETI(G->self, fld::touch, 583993, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	QSETF(G->self, fld::count, 583997, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	QSETI(G->self, fld::think, 584000, E(G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	QSETI(G->self, fld::ad_jumptouch, 584002, G->other);
	// if (self.ad_classgroup != other.ad_classgroup && other.takedamage) {
	t0 = E(G->self)->ad_classgroup != E(G->other)->ad_classgroup;
	if (t0 && E(G->other)->takedamage)
	{
		// if ( vlen(self.velocity) > 300 ) {
		t0 = qbi::vlen(E(G->self)->velocity) > 300.0f;
		if (QI(t0))
		{
			// ad_ldmg = 5 + 5*random();
			t0 = 5.0f * qbi::random();
			ad_ldmg = 5.0f + t0;
			// ad_T_Damage (other, self, self, ad_ldmg, ad_DAMARMOR);
			qc::ad_T_Damage(G->other, G->self, G->self, ad_ldmg, G->TRUE_);
			// ad_spawn_touchblood (self.enemy, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood(QI(QF(E(G->self)->enemy)), QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
		}
		// if (self.health < 1) return; // QVR: dead of its own blow (a barrel's blast): its death's frames stand (VR_Leap_BlowEnded)
	}
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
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
				QSETI(G->self, fld::think, 584044, E(G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	QSETF(G->self, fld::nextthink, 584047, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:276
void ad_spider_leap1 ()
{
	QCPP_ENTERF(17286, 2);
	// void() ad_spider_leap1 =[ $jump1, ad_spider_leap2 ] {ad_ai_face();
	QCPP_STATE(80.0f, G->ad_spider_leap2);
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	QSETF(G->self, fld::jump_flag, 584053, G->time + G->VR_ATT_DAGGER_);
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:280
void ad_spider_leap2 ()
{
	QCPP_ENTERF(17287, 2);
	// void() ad_spider_leap2 =[ $jump3, ad_spider_leap3 ] {ad_ai_face();};
	QCPP_STATE(82.0f, G->ad_spider_leap3);
	QCPP_CALL(584058, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:281
void ad_spider_leap3 ()
{
	QCPP_ENTERF(17288, 2);
	float t0;
	glm::vec3 v0;
	// void() ad_spider_leap3 =[ $jump5, ad_spider_leap4 ] {
	QCPP_STATE(84.0f, G->ad_spider_leap4);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	QSETF(G->self, fld::jump_flag, 584063, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_Spider_JumpTouch;
	QSETI(G->self, fld::touch, 584065, G->ad_Spider_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * E(G->self)->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->ad_jumpdist.z);
	QSETV3(G->self, fld::velocity, 584074, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF(G->self, fld::origin_z, 584078, E(G->self)->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 584084, t0);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 584087, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:291
void ad_spider_leap4 ()
{
	QCPP_ENTERF(17289, 2);
	// void() ad_spider_leap4 =[ $jump7, ad_spider_leap5 ] {};
	QCPP_STATE(86.0f, G->ad_spider_leap5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:292
void ad_spider_leap5 ()
{
	QCPP_ENTERF(17290, 2);
	// void() ad_spider_leap5 =[ $jump8, ad_spider_leap6 ] {};
	QCPP_STATE(87.0f, G->ad_spider_leap6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:293
void ad_spider_leap6 ()
{
	QCPP_ENTERF(17291, 2);
	// void() ad_spider_leap6 =[ $jump9, ad_spider_leap7 ] {};
	QCPP_STATE(88.0f, G->ad_spider_leap7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:294
void ad_spider_leap7 ()
{
	QCPP_ENTERF(17292, 3);
	float t0, t1;
	// void() ad_spider_leap7 =[ $jump10, ad_spider_leap8 ] {
	QCPP_STATE(89.0f, G->ad_spider_leap8);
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
		QSETF(G->self, fld::ideal_yaw, 584109, t0);
		// self.think = ad_spider_leap3;
		QSETI(G->self, fld::think, 584111, G->ad_spider_leap3);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 584114, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:304
void ad_spider_leap8 ()
{
	QCPP_ENTERF(17293, 3);
	// void() ad_spider_leap8 =[ $jump11, ad_spider_leap9] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(90.0f, G->ad_spider_leap9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(584119, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:305
void ad_spider_leap9 ()
{
	QCPP_ENTERF(17294, 3);
	// void() ad_spider_leap9 =[ $jump13, ad_spider_leap10] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(92.0f, G->ad_spider_leap10);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(584123, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:306
void ad_spider_leap10 ()
{
	QCPP_ENTERF(17295, 2);
	// void() ad_spider_leap10 =[ $jump15, ad_spider_run1] {ad_ai_resetangles();};
	QCPP_STATE(94.0f, G->ad_spider_run1);
	QCPP_CALL(584126, 0, qct::ad_ai_resetangles);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:311
void ad_spider_idleup1 ()
{
	QCPP_ENTERF(17296, 2);
	// void() ad_spider_idleup1 =[ $idleup1, ad_spider_idleup2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_spider_idleup2);
	QCPP_CALL(584129, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(584130, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:312
void ad_spider_idleup2 ()
{
	QCPP_ENTERF(17297, 2);
	// void() ad_spider_idleup2 =[ $idleup2, ad_spider_idleup3 ] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_spider_idleup3);
	QCPP_CALL(584133, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:313
void ad_spider_idleup3 ()
{
	QCPP_ENTERF(17298, 2);
	// void() ad_spider_idleup3 =[ $idleup3, ad_spider_idleup4 ] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_spider_idleup4);
	QCPP_CALL(584136, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:314
void ad_spider_idleup4 ()
{
	QCPP_ENTERF(17299, 2);
	// void() ad_spider_idleup4 =[ $idleup4, ad_spider_idleup5 ] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_spider_idleup5);
	QCPP_CALL(584139, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:315
void ad_spider_idleup5 ()
{
	QCPP_ENTERF(17300, 2);
	// void() ad_spider_idleup5 =[ $idleup5, ad_spider_idleup6 ] {ad_ai_stand();};
	QCPP_STATE(17.0f, G->ad_spider_idleup6);
	QCPP_CALL(584142, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:316
void ad_spider_idleup6 ()
{
	QCPP_ENTERF(17301, 2);
	// void() ad_spider_idleup6 =[ $idleup6, ad_spider_idleup7 ] {ad_ai_stand();};
	QCPP_STATE(18.0f, G->ad_spider_idleup7);
	QCPP_CALL(584145, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:317
void ad_spider_idleup7 ()
{
	QCPP_ENTERF(17302, 2);
	// void() ad_spider_idleup7 =[ $idleup7, ad_spider_idleup8 ] {ad_ai_stand();};
	QCPP_STATE(19.0f, G->ad_spider_idleup8);
	QCPP_CALL(584148, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:318
void ad_spider_idleup8 ()
{
	QCPP_ENTERF(17303, 2);
	// void() ad_spider_idleup8 =[ $idleup8, ad_spider_idleup9 ] {ad_ai_stand();};
	QCPP_STATE(20.0f, G->ad_spider_idleup9);
	QCPP_CALL(584151, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:319
void ad_spider_idleup9 ()
{
	QCPP_ENTERF(17304, 2);
	// void() ad_spider_idleup9 =[ $idleup9, ad_spider_idleup10 ] {ad_ai_stand();};
	QCPP_STATE(21.0f, G->ad_spider_idleup10);
	QCPP_CALL(584154, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:320
void ad_spider_idleup10 ()
{
	QCPP_ENTERF(17305, 2);
	// void() ad_spider_idleup10 =[ $idleup10, ad_spider_idleup11 ] {ad_ai_stand();};
	QCPP_STATE(22.0f, G->ad_spider_idleup11);
	QCPP_CALL(584157, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:321
void ad_spider_idleup11 ()
{
	QCPP_ENTERF(17306, 2);
	// void() ad_spider_idleup11 =[ $idleup11, ad_spider_idleup12 ] {ad_ai_stand();};
	QCPP_STATE(23.0f, G->ad_spider_idleup12);
	QCPP_CALL(584160, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:322
void ad_spider_idleup12 ()
{
	QCPP_ENTERF(17307, 2);
	// void() ad_spider_idleup12 =[ $idleup12, ad_spider_idleup13 ] {ad_ai_stand();};
	QCPP_STATE(24.0f, G->ad_spider_idleup13);
	QCPP_CALL(584163, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:323
void ad_spider_idleup13 ()
{
	QCPP_ENTERF(17308, 2);
	// void() ad_spider_idleup13 =[ $idleup13, ad_spider_idleup1 ] {ad_ai_stand();};
	QCPP_STATE(25.0f, G->ad_spider_idleup1);
	QCPP_CALL(584166, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:327
void ad_spider_droptouch ()
{
	QCPP_ENTERF(17309, 2);
	float t0;
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.flags = self.flags - ad_FL_ONGROUND;
			QSETF(G->self, fld::flags, 584178, E(G->self)->flags - G->FL_ONGROUND_);
			// self.origin_z = self.origin_z + 8;
			QSETF(G->self, fld::origin_z, 584182, E(G->self)->origin.z + 8.0f);
			// setorigin(self, self.origin);  // raise up
			QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
			// self.ad_attack_timer = time + 1;  // reset timer
			QSETF(G->self, fld::ad_attack_timer, 584188, G->time + 1.0f);
			// makevectors (self.angles);
			QBUILTIN(qb::makevectors, E(G->self)->angles);
			// self.velocity = v_forward * 100 + '0 0 200';
			QSETV3(G->self, fld::velocity, 584194, (G->v_forward * 100.0f) + glm::vec3(0.0f, 0.0f, 200.0f));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 584197, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 584199, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.view_ofs = '0 0 0';
	QSETV3(G->self, fld::view_ofs, 584205, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.view_ofs_z = self.maxs_z*0.5;
	QSETF(G->self, fld::view_ofs_z, 584209, E(G->self)->maxs.z * 0.5f);
	// self.touch = ad_SUB_Null;   // No more jump touching
	QSETI(G->self, fld::touch, 584211, G->ad_SUB_Null);
	// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and warn other monsters
	qc::ad_FoundHuntTarget(G->TRUE_);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_monster_sightsound();
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		qc::ad_monster_sightsound();
	}
	// self.ad_th_stand = ad_spider_idle1;
	QSETI(G->self, fld::ad_th_stand, 584221, G->ad_spider_idle1);
	// self.ad_th_walk = ad_spider_walk1;
	QSETI(G->self, fld::ad_th_walk, 584223, G->ad_spider_walk1);
	// self.ad_th_run = ad_spider_run1;
	QSETI(G->self, fld::ad_th_run, 584225, G->ad_spider_run1);
	// self.ad_th_slide = ad_spider_slide1;
	QSETI(G->self, fld::ad_th_slide, 584227, G->ad_spider_slide1);
	// self.ad_th_melee = ad_spider_bite1;
	QSETI(G->self, fld::ad_th_melee, 584229, G->ad_spider_bite1);
	// if (self.spawnflags & ad_MON_SPIDER_LARGE) self.ad_th_missile = ad_spider_spit1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETI(G->self, fld::ad_th_missile, 584235, G->ad_spider_spit1);
		// else self.ad_th_jump = ad_spider_leap1;
	}
	else
	{
		QSETI(G->self, fld::ad_th_jump, 584238, G->ad_spider_leap1);
		// if (!self.enemy) self.think = self.ad_th_stand;
	}
	if (!E(G->self)->enemy)
	{
		QSETI(G->self, fld::think, 584243, E(G->self)->ad_th_stand);
		// else self.think = self.ad_th_run;
	}
	else
	{
		QSETI(G->self, fld::think, 584247, E(G->self)->ad_th_run);
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 584250, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:374
void ad_spider_drop1 ()
{
	QCPP_ENTERF(17310, 2);
	// void() ad_spider_drop1 =[ $drop1, ad_spider_drop2 ] {};
	QCPP_STATE(26.0f, G->ad_spider_drop2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:375
void ad_spider_drop2 ()
{
	QCPP_ENTERF(17311, 2);
	// void() ad_spider_drop2 =[ $drop2, ad_spider_drop3 ] {};
	QCPP_STATE(27.0f, G->ad_spider_drop3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:376
void ad_spider_drop3 ()
{
	QCPP_ENTERF(17312, 2);
	// void() ad_spider_drop3 =[ $drop3, ad_spider_drop4 ] {};
	QCPP_STATE(28.0f, G->ad_spider_drop4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:377
void ad_spider_drop4 ()
{
	QCPP_ENTERF(17313, 2);
	// void() ad_spider_drop4 =[ $drop4, ad_spider_drop5 ] {};
	QCPP_STATE(29.0f, G->ad_spider_drop5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:378
void ad_spider_drop5 ()
{
	QCPP_ENTERF(17314, 2);
	// void() ad_spider_drop5 =[ $drop5, ad_spider_drop6 ] {};
	QCPP_STATE(30.0f, G->ad_spider_drop6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:379
void ad_spider_drop6 ()
{
	QCPP_ENTERF(17315, 4);
	// void() ad_spider_drop6 =[ $drop6, ad_spider_drop6 ] {
	QCPP_STATE(31.0f, G->ad_spider_drop6);
	// if (self.ad_attack_timer < time || self.velocity_z == 0) ad_spider_droptouch();
	if (E(G->self)->ad_attack_timer < G->time || E(G->self)->velocity.z == 0.0f)
	{
		qc::ad_spider_droptouch();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:385
void ad_spider_wakeup ()
{
	QCPP_ENTERF(17316, 3);
	float t0, t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_th_walk = self.ad_th_run = self.ad_th_slide = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_slide, 584277, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_run, 584279, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_walk, 584281, G->ad_SUB_Null);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_SPIDER_CEILING);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::spawnflags, 584287, t0);
	// self.flags = ad_FL_MONSTER;   // reset flags
	QSETF(G->self, fld::flags, 584289, G->FL_MONSTER_);
	// if (ad_engine == ad_ENG_FITZ) self.origin_z = self.origin_z - 8;
	if (G->ad_engine == G->TRUE_)
	{
		QSETF(G->self, fld::origin_z, 584295, E(G->self)->origin.z - 8.0f);
		// else self.origin_z = self.origin_z - 32; // Unstick from ceiling
	}
	else
	{
		QSETF(G->self, fld::origin_z, 584300, E(G->self)->origin.z - 32.0f);
		// setorigin(self, self.origin);  // Move down slightly
	}
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.movetype = ad_MOVETYPE_TOSS;  // Affected by gravity
	QSETF(G->self, fld::movetype, 584305, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 584307, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_attack_timer = time + 1;  // Stuck timer
	QSETF(G->self, fld::ad_attack_timer, 584310, G->time + 1.0f);
	// self.ad_classmove = ad_MON_MOVEWALK;  // Back to walking/running
	QSETF(G->self, fld::ad_classmove, 584312, G->TRUE_);
	// self.ad_pain_finished = time + 1.5; // No pain
	QSETF(G->self, fld::ad_pain_finished, 584315, G->time + 1.5f);
	// ad_SUB_AttackFinished(2 + random()); // No attacking
	qc::ad_SUB_AttackFinished(2.0f + qbi::random());
	// makevectors (self.angles);   // Move towards face direction
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = v_forward * 50;  // Slight nudge forward
	QSETV3(G->self, fld::velocity, 584323, G->v_forward * 50.0f);
	// self.touch = ad_spider_droptouch;  // Touch something?
	QSETI(G->self, fld::touch, 584325, G->ad_spider_droptouch);
	// if (!self.jump_flag)
	if (!QI(E(G->self)->jump_flag))
	{
		// self.jump_flag = time + 1 + random()*2; // Don't jump straight away
		t0 = G->time + 1.0f;
		t1 = qbi::random() * 2.0f;
		t0 = t0 + t1;
		QSETF(G->self, fld::jump_flag, 584333, t0);
	}
	// ad_spider_drop1();      // Turn around, cat tricks!
	qc::ad_spider_drop1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:421
void ad_spider_growangle ()
{
	QCPP_ENTERF(17317, 6);
	float t0;
	// void() ad_spider_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = E(G->self)->angles.y + E(G->self)->lefty;
	QSETF(G->self, fld::angles_y, 584340, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:422
void ad_spider_grow1 ()
{
	QCPP_ENTERF(17318, 2);
	// void() ad_spider_grow1 = [ $grow1, ad_spider_grow2 ] {};
	QCPP_STATE(32.0f, G->ad_spider_grow2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:423
void ad_spider_grow2 ()
{
	QCPP_ENTERF(17319, 2);
	// void() ad_spider_grow2 = [ $grow2, ad_spider_grow3 ] {ad_spider_growangle();};
	QCPP_STATE(33.0f, G->ad_spider_grow3);
	QCPP_CALL(584346, 0, qct::ad_spider_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:424
void ad_spider_grow3 ()
{
	QCPP_ENTERF(17320, 2);
	// void() ad_spider_grow3 = [ $grow3, ad_spider_grow4 ] {ad_spider_growangle();};
	QCPP_STATE(34.0f, G->ad_spider_grow4);
	QCPP_CALL(584349, 0, qct::ad_spider_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:425
void ad_spider_grow4 ()
{
	QCPP_ENTERF(17321, 2);
	// void() ad_spider_grow4 = [ $grow4, ad_spider_grow5 ] {ad_spider_growangle();};
	QCPP_STATE(35.0f, G->ad_spider_grow5);
	QCPP_CALL(584352, 0, qct::ad_spider_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:426
void ad_spider_grow5 ()
{
	QCPP_ENTERF(17322, 2);
	// void() ad_spider_grow5 = [ $grow5, ad_spider_grow6 ] {ad_spider_growangle();};
	QCPP_STATE(36.0f, G->ad_spider_grow6);
	QCPP_CALL(584355, 0, qct::ad_spider_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:427
void ad_spider_grow6 ()
{
	QCPP_ENTERF(17323, 2);
	// void() ad_spider_grow6 = [ $grow6, ad_spider_grow7 ] {ad_spider_growangle();};
	QCPP_STATE(37.0f, G->ad_spider_grow7);
	QCPP_CALL(584358, 0, qct::ad_spider_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:428
void ad_spider_grow7 ()
{
	QCPP_ENTERF(17324, 2);
	// void() ad_spider_grow7 = [ $grow7, ad_spider_grow8 ] {ad_spider_growangle();};
	QCPP_STATE(38.0f, G->ad_spider_grow8);
	QCPP_CALL(584361, 0, qct::ad_spider_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:429
void ad_spider_grow8 ()
{
	QCPP_ENTERF(17325, 2);
	// void() ad_spider_grow8 = [ $grow8, ad_spider_grow9 ] {ad_spider_growangle();};
	QCPP_STATE(39.0f, G->ad_spider_grow9);
	QCPP_CALL(584364, 0, qct::ad_spider_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:430
void ad_spider_grow9 ()
{
	QCPP_ENTERF(17326, 2);
	// void() ad_spider_grow9 = [ $grow9, ad_spider_grow10] {ad_spider_growangle();};
	QCPP_STATE(40.0f, G->ad_spider_grow10);
	QCPP_CALL(584367, 0, qct::ad_spider_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:431
void ad_spider_grow10 ()
{
	QCPP_ENTERF(17327, 3);
	float t0;
	// void() ad_spider_grow10= [ $grow10, ad_spider_run1 ] {
	QCPP_STATE(41.0f, G->ad_spider_run1);
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		QSETF(G->self, fld::health, 584375, E(G->self)->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed(G->self, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// self.angles_y = self.angles_y + self.lefty;
	t0 = E(G->self)->angles.y + E(G->self)->lefty;
	QSETF(G->self, fld::angles_y, 584384, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_spider_idle1;
	QSETI(G->self, fld::ad_th_stand, 584388, G->ad_spider_idle1);
	// self.ad_th_walk = ad_spider_walk1;
	QSETI(G->self, fld::ad_th_walk, 584390, G->ad_spider_walk1);
	// self.ad_th_run = ad_spider_run1;
	QSETI(G->self, fld::ad_th_run, 584392, G->ad_spider_run1);
	// self.ad_th_slide = ad_spider_slide1;
	QSETI(G->self, fld::ad_th_slide, 584394, G->ad_spider_slide1);
	// self.ad_th_melee = ad_spider_bite1;
	QSETI(G->self, fld::ad_th_melee, 584396, G->ad_spider_bite1);
	// if (self.spawnflags & ad_MON_SPIDER_LARGE) self.ad_th_missile = ad_spider_spit1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETI(G->self, fld::ad_th_missile, 584402, G->ad_spider_spit1);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_th_jump = ad_spider_leap1;
	QSETI(G->self, fld::ad_th_jump, 584405, G->ad_spider_leap1);
	// self.ad_th_jumpexit = ad_spider_leap9;
	QSETI(G->self, fld::ad_th_jumpexit, 584407, G->ad_spider_leap9);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:461
void ad_spider_grow ()
{
	QCPP_ENTERF(17328, 7);
	int t0;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run  = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_run, 584410, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_walk, 584412, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_stand, 584414, G->ad_SUB_Null);
	// if (random() < 0.5) self.lefty = 36;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETF(G->self, fld::lefty, 584419, 36.0f);
		// else self.lefty = -36;
	}
	else
	{
		QSETF(G->self, fld::lefty, 584422, -36.0f);
		// ad_monster_sightsound();
	}
	qc::ad_monster_sightsound();
	// ad_spider_grow1();
	qc::ad_spider_grow1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:471
void ad_spider_paind1 ()
{
	QCPP_ENTERF(17329, 2);
	// void() ad_spider_paind1 =[ $paindown1, ad_spider_paind2 ] {};
	QCPP_STATE(96.0f, G->ad_spider_paind2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:472
void ad_spider_paind2 ()
{
	QCPP_ENTERF(17330, 2);
	// void() ad_spider_paind2 =[ $paindown3, ad_spider_paind3 ] {};
	QCPP_STATE(98.0f, G->ad_spider_paind3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:473
void ad_spider_paind3 ()
{
	QCPP_ENTERF(17331, 2);
	// void() ad_spider_paind3 =[ $paindown5, ad_spider_paind4 ] {};
	QCPP_STATE(100.0f, G->ad_spider_paind4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:474
void ad_spider_paind4 ()
{
	QCPP_ENTERF(17332, 2);
	// void() ad_spider_paind4 =[ $paindown7, ad_spider_paind5 ] {};
	QCPP_STATE(102.0f, G->ad_spider_paind5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:475
void ad_spider_paind5 ()
{
	QCPP_ENTERF(17333, 2);
	// void() ad_spider_paind5 =[ $paindown9, ad_spider_run1 ] {};
	QCPP_STATE(104.0f, G->ad_spider_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:479
void ad_spider_painu1 ()
{
	QCPP_ENTERF(17334, 2);
	// void() ad_spider_painu1 =[ $painup1, ad_spider_painu2 ] {};
	QCPP_STATE(106.0f, G->ad_spider_painu2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:480
void ad_spider_painu2 ()
{
	QCPP_ENTERF(17335, 2);
	// void() ad_spider_painu2 =[ $painup3, ad_spider_painu3 ] {};
	QCPP_STATE(108.0f, G->ad_spider_painu3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:481
void ad_spider_painu3 ()
{
	QCPP_ENTERF(17336, 2);
	// void() ad_spider_painu3 =[ $painup5, ad_spider_painu4 ] {};
	QCPP_STATE(110.0f, G->ad_spider_painu4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:482
void ad_spider_painu4 ()
{
	QCPP_ENTERF(17337, 2);
	// void() ad_spider_painu4 =[ $painup6, ad_spider_run1 ] {};
	QCPP_STATE(111.0f, G->ad_spider_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:486
void ad_spider_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(17338, 4);
	float t0;
	int t1;
	// if (self.spawnflags & ad_MON_SPIDER_CEILING) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_pain_finished = time + 1;
		QSETF(G->self, fld::ad_pain_finished, 584450, G->time + 1.0f);
		// ad_spider_wakeup();
		qc::ad_spider_wakeup();
		// return;
		QCPP_LEAVE(); return;
	}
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
		t1 = QCPP_ADDRESS(G->self, fld::ad_pain_finished, 584477);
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
				t1 = QCPP_ADDRESS(G->self, fld::ad_pain_finished, 584490);
				QCPP_STOREP(t1, QI(G->time + 0.400000006f));
				// self.ad_axhitme = 0;
				QSETF(G->self, fld::ad_axhitme, 584492, 0.0f);
			}
			// if ( self.frame > $atkup8 && self.frame < $atkloop10 ) ad_spider_painu1();
			t0 = E(G->self)->frame > 65.0f;
			if (QI(t0))
			{
				t1 = QI(E(G->self)->frame < 79.0f);
			}
			if (t0 && QF(t1))
			{
				qc::ad_spider_painu1();
				// };
				QCPP_LEAVE(); return;
			}
			// else ad_spider_paind1();
			qc::ad_spider_paind1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:517
void ad_spider_die1 ()
{
	QCPP_ENTERF(17339, 2);
	// void() ad_spider_die1  =[ $death1, ad_spider_die2 ] {};
	QCPP_STATE(114.0f, G->ad_spider_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:518
void ad_spider_die2 ()
{
	QCPP_ENTERF(17340, 2);
	// void() ad_spider_die2  =[ $death3, ad_spider_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(116.0f, G->ad_spider_die3);
	QCPP_CALL(584508, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:519
void ad_spider_die3 ()
{
	QCPP_ENTERF(17341, 2);
	// void() ad_spider_die3  =[ $death5, ad_spider_die4 ] {ad_monster_check_gib();
	QCPP_STATE(118.0f, G->ad_spider_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 584512, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:521
void ad_spider_die4 ()
{
	QCPP_ENTERF(17342, 2);
	// void() ad_spider_die4  =[ $death7, ad_spider_die5 ] {};
	QCPP_STATE(120.0f, G->ad_spider_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:522
void ad_spider_die5 ()
{
	QCPP_ENTERF(17343, 2);
	// void() ad_spider_die5  =[ $death9, ad_spider_die6 ] {};
	QCPP_STATE(122.0f, G->ad_spider_die6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:523
void ad_spider_die6 ()
{
	QCPP_ENTERF(17344, 2);
	// void() ad_spider_die6  =[ $death11, ad_spider_die7 ] {};
	QCPP_STATE(124.0f, G->ad_spider_die7);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:524
void ad_spider_die7 ()
{
	QCPP_ENTERF(17345, 2);
	// void() ad_spider_die7  =[ $death13, ad_spider_die8 ] {};
	QCPP_STATE(126.0f, G->ad_spider_die8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:525
void ad_spider_die8 ()
{
	QCPP_ENTERF(17346, 2);
	// void() ad_spider_die8  =[ $death15, ad_spider_die9 ] {};
	QCPP_STATE(128.0f, G->ad_spider_die9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:526
void ad_spider_die9 ()
{
	QCPP_ENTERF(17347, 2);
	// void() ad_spider_die9  =[ $death17, ad_spider_die10] {ad_monster_death_postcheck();};
	QCPP_STATE(130.0f, G->ad_spider_die10);
	QCPP_CALL(584526, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:527
void ad_spider_die10 ()
{
	QCPP_ENTERF(17348, 2);
	// void() ad_spider_die10  =[ $death19, ad_spider_die10] {ad_monster_deadbody_check();};
	QCPP_STATE(132.0f, G->ad_spider_die10);
	QCPP_CALL(584529, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:531
void ad_spider_die ()
{
	QCPP_ENTERF(17349, 6);
	// self.max_health = ad_MON_NOGIBVELOCITY;
	QSETF(G->self, fld::max_health, 584531, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// if (self.spawnflags & ad_MON_SPIDER_CEILING)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_gibondeath = ad_TRUE;
		QSETF(G->self, fld::ad_gibondeath, 584537, G->TRUE_);
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "spider/death1.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69544, "spider/death1.wav"), 1.0f, G->TRUE_);
		// ad_spider_die1();
		qc::ad_spider_die1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:554
void ad_monster_spider ()
{
	QCPP_ENTERF(17350, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_SPIDER_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = "progs/mon_spiderg.mdl";
		QSETI(G->self, fld::mdl, 584558, QSTR(69545, "progs/mon_spiderg.mdl"));
		// self.ad_headmdl = "progs/h_spiderg.mdl";  // Front Jaws
		QSETI(G->self, fld::ad_headmdl, 584560, QSTR(69546, "progs/h_spiderg.mdl"));
		// self.ad_gib1mdl = "progs/gib_spidlegg.mdl"; // Single Leg
		QSETI(G->self, fld::ad_gib1mdl, 584562, QSTR(69547, "progs/gib_spidlegg.mdl"));
		// self.ad_gib2mdl = "progs/gib_spidbodyg.mdl"; // Back Body
		QSETI(G->self, fld::ad_gib2mdl, 584564, QSTR(69548, "progs/gib_spidbodyg.mdl"));
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
		// precache_model (self.ad_headmdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
		// precache_model (self.ad_gib1mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
		// precache_model (self.ad_gib2mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
		// precache_model (ad_MODEL_PROJ_SPID);   // Spit Projectile
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_SPID);
	}
	// if (!(self.spawnflags & ad_MON_SPIDER_LARGE) ||
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	if (!QI(t0))
	{
		// self.ad_classtype == ad_CT_CACHESPIDER) {
		t1 = E(G->self)->ad_classtype == G->ad_CT_CACHESPIDER;
	}
	if (t0 || t1)
	{
		// self.mdl = "progs/mon_spiderb.mdl";
		QSETI(G->self, fld::mdl, 584584, QSTR(69549, "progs/mon_spiderb.mdl"));
		// self.ad_headmdl = "progs/h_spiderb.mdl";  // Front Jaws
		QSETI(G->self, fld::ad_headmdl, 584586, QSTR(69550, "progs/h_spiderb.mdl"));
		// self.ad_gib1mdl = "progs/gib_spidlegb.mdl"; // Single Leg
		QSETI(G->self, fld::ad_gib1mdl, 584588, QSTR(69551, "progs/gib_spidlegb.mdl"));
		// self.ad_gib2mdl = "progs/gib_spidbodyb.mdl"; // Back Body
		QSETI(G->self, fld::ad_gib2mdl, 584590, QSTR(69552, "progs/gib_spidbodyb.mdl"));
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
		// precache_model (self.ad_headmdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_headmdl));
		// precache_model (self.ad_gib1mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
		// precache_model (self.ad_gib2mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib2mdl));
	}
	// self.ad_gib1frame = 9;
	QSETF(G->self, fld::ad_gib1frame, 584600, 9.0f);
	// self.ad_idle_sound = "spider/idle1.wav";
	QSETI(G->self, fld::ad_idle_sound, 584602, QSTR(69553, "spider/idle1.wav"));
	// self.ad_idle_sound2 = "spider/hiss2.wav";
	QSETI(G->self, fld::ad_idle_sound2, 584604, QSTR(69554, "spider/hiss2.wav"));
	// self.ad_idle_soundcom = "spider/idle1.wav";
	QSETI(G->self, fld::ad_idle_soundcom, 584606, QSTR(69553, "spider/idle1.wav"));
	// self.ad_idle_soundcom2 = "spider/hiss3.wav";
	QSETI(G->self, fld::ad_idle_soundcom2, 584608, QSTR(69555, "spider/hiss3.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound (self.ad_idle_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound2));
	// precache_sound (self.ad_idle_soundcom);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_soundcom));
	// precache_sound (self.ad_idle_soundcom2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_soundcom2));
	// precache_sound("spider/death1.wav");
	QBUILTIN(qb::precache_sound, QSTR(69544, "spider/death1.wav"));
	// self.ad_pain_sound = "spider/pain1.wav";
	QSETI(G->self, fld::ad_pain_sound, 584620, QSTR(69417, "spider/pain1.wav"));
	// self.ad_pain_sound2 = "spider/pain2.wav";
	QSETI(G->self, fld::ad_pain_sound2, 584622, QSTR(69418, "spider/pain2.wav"));
	// precache_sound(self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound(self.ad_pain_sound2);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound2));
	// precache_sound("spider/miss.wav");
	QBUILTIN(qb::precache_sound, QSTR(67638, "spider/miss.wav"));
	// precache_sound("spider/attackmunch.wav");
	QBUILTIN(qb::precache_sound, QSTR(69542, "spider/attackmunch.wav"));
	// precache_sound("spider/attacktear.wav");
	QBUILTIN(qb::precache_sound, QSTR(69543, "spider/attacktear.wav"));
	// precache_sound("spider/jumpland.wav");
	QBUILTIN(qb::precache_sound, QSTR(69556, "spider/jumpland.wav"));
	// self.ad_sight_sound = "spider/hiss1.wav";
	QSETI(G->self, fld::ad_sight_sound, 584636, QSTR(69557, "spider/hiss1.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_classtype != ad_CT_CACHESPIDER) ad_setup_spider();
	if (E(G->self)->ad_classtype != G->ad_CT_CACHESPIDER)
	{
		qc::ad_setup_spider();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:616
void ad_monster_wraithminion ()
{
	QCPP_ENTERF(17351, 5);
	// self.ad_classtype = ad_CT_CACHESPIDER;
	QSETF(G->self, fld::ad_classtype, 584645, G->ad_CT_CACHESPIDER);
	// self.spawnflags = ad_MON_SPIDER_LARGE; // Precache both spiders
	QSETF(G->self, fld::spawnflags, 584647, G->VR_ATT_DAGGER_);
	// ad_monster_spider();
	qc::ad_monster_spider();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:624
void ad_setup_spider ()
{
	QCPP_ENTERF(17352, 7);
	int t0;
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 584651, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 584653, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 584658, G->TRUE_);
	}
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 584660, 0.0f);
	// self.ad_pain_flinch = 10;    // Always flinch
	QSETF(G->self, fld::ad_pain_flinch, 584662, 10.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;
	QSETF(G->self, fld::ad_steptype, 584664, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 584666, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 584668, G->TRUE_);
	// self.ad_meleeoffset = '24 0 20';  // Bite attack offset
	QSETV3(G->self, fld::ad_meleeoffset, 584670, glm::vec3(24.0f, 0.0f, 20.0f));
	// self.ad_attack_offset = '14 0 8';  // Used by green spider, at jaws
	QSETV3(G->self, fld::ad_attack_offset, 584672, glm::vec3(14.0f, 0.0f, 8.0f));
	// self.ad_movespeed = 1;     // Can never be a turret
	QSETF(G->self, fld::ad_movespeed, 584674, 1.0f);
	// self.ad_deathstring = " was bitten by a Spider\n";
	QSETI(G->self, fld::ad_deathstring, 584676, QSTR(69561, " was bitten by a Spider\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 584678, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 584680, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 584682, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 584684, 0.0f);
	// self.ad_th_checkattack = ad_SpiderCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 584686, G->ad_SpiderCheckAttack);
	// self.ad_th_pain = ad_spider_pain;
	QSETI(G->self, fld::ad_th_pain, 584688, G->ad_spider_pain);
	// self.ad_th_die = ad_spider_die;
	QSETI(G->self, fld::ad_th_die, 584690, G->ad_spider_die);
	// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONSPIDER;
	if (!QI(E(G->self)->ad_classtype))
	{
		QSETF(G->self, fld::ad_classtype, 584694, G->ad_CT_MONSPIDER);
	}
	// self.ad_classgroup = ad_CG_SPIDER;
	QSETF(G->self, fld::ad_classgroup, 584696, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 584698, G->TRUE_);
	// if (self.spawnflags & ad_MON_SPIDER_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.health < 1) self.health = 75;
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 584707, 75.0f);
		}
		// self.ad_gibhealth = -25;
		QSETF(G->self, fld::ad_gibhealth, 584709, -25.0f);
		// self.ad_poisonous = ad_TRUE;  // Always poisonous
		QSETF(G->self, fld::ad_poisonous, 584711, G->TRUE_);
		// self.ad_th_missile = ad_spider_spit1;
		QSETI(G->self, fld::ad_th_missile, 584713, G->ad_spider_spit1);
		// else {
		// if (self.health < 1) self.health = 30;
	}
	else
	{
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 584719, 30.0f);
		}
		// self.ad_gibhealth = -20;
		QSETF(G->self, fld::ad_gibhealth, 584721, -20.0f);
		// self.ad_poisonous = ad_FALSE;  // Large only are poisonous
		QSETF(G->self, fld::ad_poisonous, 584723, 0.0f);
		// self.ad_th_jump = ad_spider_leap1;
		QSETI(G->self, fld::ad_th_jump, 584725, G->ad_spider_leap1);
		// self.ad_th_jumpexit = ad_spider_leap9;
		QSETI(G->self, fld::ad_th_jumpexit, 584727, G->ad_spider_leap9);
		// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '400 0 200';
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_jumpdist) != 0.0f);
		if (t0)
		{
			QSETV3(G->self, fld::ad_jumpdist, 584733, glm::vec3(400.0f, 0.0f, 200.0f));
		}
		// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPSPIDERNEAR;
		if (E(G->self)->ad_jumprange.x <= 0.0f)
		{
			QSETF(G->self, fld::ad_jumprange_x, 584738, G->VR_TD_FROM_);
		}
		// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPSPIDERFAR;
		if (E(G->self)->ad_jumprange.y <= E(G->self)->ad_jumprange.x)
		{
			QSETF(G->self, fld::ad_jumprange_y, 584744, G->MAX_CHARMER_DISTANCE_);
		}
		// if (self.ad_dangle) {
	}
	if (E(G->self)->ad_dangle != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_MON_SPIDER_CEILING;
		QSETF(G->self, fld::spawnflags, 584751, (float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.spawnflags & ad_MON_SPIDER_CEILING) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_spider_idleup1;
		QSETI(G->self, fld::ad_th_walk, 584757, G->ad_spider_idleup1);
		QSETI(G->self, fld::ad_th_stand, 584759, G->ad_spider_idleup1);
		// self.ad_th_run = self.ad_th_slide = ad_spider_wakeup;
		QSETI(G->self, fld::ad_th_slide, 584761, G->ad_spider_wakeup);
		QSETI(G->self, fld::ad_th_run, 584763, G->ad_spider_wakeup);
		// self.ad_th_melee = self.ad_th_missile = self.ad_th_jump = ad_spider_wakeup;
		QSETI(G->self, fld::ad_th_jump, 584765, G->ad_spider_wakeup);
		QSETI(G->self, fld::ad_th_missile, 584767, G->ad_spider_wakeup);
		QSETI(G->self, fld::ad_th_melee, 584769, G->ad_spider_wakeup);
		// else if (self.ad_classtype == ad_CT_MINIONSPIDER) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MINIONSPIDER)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_spider_grow;
		QSETI(G->self, fld::ad_th_run, 584775, G->ad_spider_grow);
		QSETI(G->self, fld::ad_th_walk, 584777, G->ad_spider_grow);
		QSETI(G->self, fld::ad_th_stand, 584779, G->ad_spider_grow);
		// self.ad_th_melee = self.ad_th_slide = ad_SUB_Null;
		QSETI(G->self, fld::ad_th_slide, 584781, G->ad_SUB_Null);
		QSETI(G->self, fld::ad_th_melee, 584783, G->ad_SUB_Null);
		// self.ad_th_missile = self.ad_th_jump = ad_SUB_Null;
		QSETI(G->self, fld::ad_th_jump, 584785, G->ad_SUB_Null);
		QSETI(G->self, fld::ad_th_missile, 584787, G->ad_SUB_Null);
		// else {
		// self.ad_th_stand = ad_spider_idle1;
	}
	else
	{
		QSETI(G->self, fld::ad_th_stand, 584790, G->ad_spider_idle1);
		// self.ad_th_walk = ad_spider_walk1;
		QSETI(G->self, fld::ad_th_walk, 584792, G->ad_spider_walk1);
		// self.ad_th_run = ad_spider_run1;
		QSETI(G->self, fld::ad_th_run, 584794, G->ad_spider_run1);
		// self.ad_th_melee = ad_spider_bite1;
		QSETI(G->self, fld::ad_th_melee, 584796, G->ad_spider_bite1);
		// self.ad_th_slide = ad_spider_slide1;
		QSETI(G->self, fld::ad_th_slide, 584798, G->ad_spider_slide1);
		// ad_monster_start();
	}
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_spider.qc:709
void ad_minion_spider (glm::vec3 ad_minion_org, int ad_minion_targ)
{
	QCPP_ENTERF(17353, 2);
	float t0;
	int ad_minion;
	// if (ad_entity_pcontent(ad_minion_org)) return;
	t0 = qc::ad_entity_pcontent(ad_minion_org) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// ad_update_minioncount(self.owner, 1);  // Update spawn counters
	qc::ad_update_minioncount(QI(QF(E(G->self)->owner)), 1.0f);
	// ad_minion = spawn();
	ad_minion = QBUILTINI(qb::spawn);
	// ad_minion.classname = "monster_spider"; // For function searching
	QSETI(ad_minion, fld::classname, 584812, QSTR(57080, "monster_spider"));
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	QBUILTIN(qb::setorigin, ad_minion, ad_minion_org);
	// ad_minion.owner = self.owner;    // Spawner Parent Link
	QSETI(ad_minion, fld::owner, 584818, E(G->self)->owner);
	// self.owner = ad_minion;     // Stop gibs interacting with minion
	QSETI(G->self, fld::owner, 584820, ad_minion);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	QSETF(ad_minion, fld::flags, 584822, 0.0f);
	QSETF(ad_minion, fld::effects, 584824, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	QSETF(ad_minion, fld::ad_gibondeath, 584826, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONSPIDER;  // Special minion class
	QSETF(ad_minion, fld::ad_classtype, 584828, G->ad_CT_MINIONSPIDER);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	QSETI(ad_minion, fld::enemy, 584830, ad_minion_targ);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	QSETF(ad_minion, fld::ad_minion_active, 584832, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	QSETF(ad_minion, fld::ad_bodyfadeaway, 584834, G->TRUE_);
	// if (random() < 0.2) ad_minion.spawnflags = ad_MON_SPIDER_LARGE;
	t0 = qbi::random() < 0.200000003f;
	if (QI(t0))
	{
		QSETF(ad_minion, fld::spawnflags, 584839, G->VR_ATT_DAGGER_);
		// else ad_minion.spawnflags = 0;
	}
	else
	{
		QSETF(ad_minion, fld::spawnflags, 584842, 0.0f);
		// if (ad_minion.spawnflags & ad_MON_SPIDER_LARGE) {
	}
	if ((float)((int)E(ad_minion)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// ad_minion.mdl = "progs/mon_spiderg.mdl";
		QSETI(ad_minion, fld::mdl, 584848, QSTR(69545, "progs/mon_spiderg.mdl"));
		// ad_minion.ad_headmdl = "progs/h_spiderg.mdl";  // Front Jaws
		QSETI(ad_minion, fld::ad_headmdl, 584850, QSTR(69546, "progs/h_spiderg.mdl"));
		// ad_minion.ad_gib1mdl = "progs/gib_spidlegg.mdl"; // Single Leg
		QSETI(ad_minion, fld::ad_gib1mdl, 584852, QSTR(69547, "progs/gib_spidlegg.mdl"));
		// ad_minion.ad_gib2mdl = "progs/gib_spidbodyg.mdl"; // Back Body
		QSETI(ad_minion, fld::ad_gib2mdl, 584854, QSTR(69548, "progs/gib_spidbodyg.mdl"));
		// else {
		// ad_minion.mdl = "progs/mon_spiderb.mdl";
	}
	else
	{
		QSETI(ad_minion, fld::mdl, 584857, QSTR(69549, "progs/mon_spiderb.mdl"));
		// ad_minion.ad_headmdl = "progs/h_spiderb.mdl";  // Front Jaws
		QSETI(ad_minion, fld::ad_headmdl, 584859, QSTR(69550, "progs/h_spiderb.mdl"));
		// ad_minion.ad_gib1mdl = "progs/gib_spidlegb.mdl"; // Single Leg
		QSETI(ad_minion, fld::ad_gib1mdl, 584861, QSTR(69551, "progs/gib_spidlegb.mdl"));
		// ad_minion.ad_gib2mdl = "progs/gib_spidbodyb.mdl"; // Back Body
		QSETI(ad_minion, fld::ad_gib2mdl, 584863, QSTR(69552, "progs/gib_spidbodyb.mdl"));
		// ad_minion.ad_gib1frame = 9;
	}
	QSETF(ad_minion, fld::ad_gib1frame, 584865, 9.0f);
	// ad_minion.ad_idle_sound = "spider/idle1.wav";
	QSETI(ad_minion, fld::ad_idle_sound, 584867, QSTR(69553, "spider/idle1.wav"));
	// ad_minion.ad_idle_sound2 = "spider/hiss2.wav";
	QSETI(ad_minion, fld::ad_idle_sound2, 584869, QSTR(69554, "spider/hiss2.wav"));
	// ad_minion.ad_idle_soundcom = "spider/idle1.wav";
	QSETI(ad_minion, fld::ad_idle_soundcom, 584871, QSTR(69553, "spider/idle1.wav"));
	// ad_minion.ad_idle_soundcom2 = "spider/hiss3.wav";
	QSETI(ad_minion, fld::ad_idle_soundcom2, 584873, QSTR(69555, "spider/hiss3.wav"));
	// ad_minion.ad_sight_sound = "spider/hiss1.wav";
	QSETI(ad_minion, fld::ad_sight_sound, 584875, QSTR(69557, "spider/hiss1.wav"));
	// ad_minion.ad_pain_sound = "spider/pain1.wav";
	QSETI(ad_minion, fld::ad_pain_sound, 584877, QSTR(69417, "spider/pain1.wav"));
	// ad_minion.ad_pain_sound2 = "spider/pain2.wav";
	QSETI(ad_minion, fld::ad_pain_sound2, 584879, QSTR(69418, "spider/pain2.wav"));
	// ad_minion.nextthink = time + 0.01;
	QSETF(ad_minion, fld::nextthink, 584882, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_spider;
	QSETI(ad_minion, fld::think, 584884, G->ad_setup_spider);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_spider_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle1 ();
	QCPP_DONEG();
}
void ad_spider_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle2 ();
	QCPP_DONEG();
}
void ad_spider_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle3 ();
	QCPP_DONEG();
}
void ad_spider_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle4 ();
	QCPP_DONEG();
}
void ad_spider_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle5 ();
	QCPP_DONEG();
}
void ad_spider_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle6 ();
	QCPP_DONEG();
}
void ad_spider_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle7 ();
	QCPP_DONEG();
}
void ad_spider_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle8 ();
	QCPP_DONEG();
}
void ad_spider_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle9 ();
	QCPP_DONEG();
}
void ad_spider_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle10 ();
	QCPP_DONEG();
}
void ad_spider_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle11 ();
	QCPP_DONEG();
}
void ad_spider_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle12 ();
	QCPP_DONEG();
}
void ad_spider_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idle13 ();
	QCPP_DONEG();
}
void ad_spider_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_walk1 ();
	QCPP_DONEG();
}
void ad_spider_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_walk2 ();
	QCPP_DONEG();
}
void ad_spider_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_walk3 ();
	QCPP_DONEG();
}
void ad_spider_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_walk4 ();
	QCPP_DONEG();
}
void ad_spider_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_walk5 ();
	QCPP_DONEG();
}
void ad_spider_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_walk6 ();
	QCPP_DONEG();
}
void ad_spider_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_walk7 ();
	QCPP_DONEG();
}
void ad_spider_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_walk8 ();
	QCPP_DONEG();
}
void ad_spider_runpause ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runpause ();
	QCPP_DONEG();
}
void ad_spider_runp1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp1 ();
	QCPP_DONEG();
}
void ad_spider_runp2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp2 ();
	QCPP_DONEG();
}
void ad_spider_runp3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp3 ();
	QCPP_DONEG();
}
void ad_spider_runp4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp4 ();
	QCPP_DONEG();
}
void ad_spider_runp5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp5 ();
	QCPP_DONEG();
}
void ad_spider_runp6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp6 ();
	QCPP_DONEG();
}
void ad_spider_runp7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp7 ();
	QCPP_DONEG();
}
void ad_spider_runp8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp8 ();
	QCPP_DONEG();
}
void ad_spider_runp9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp9 ();
	QCPP_DONEG();
}
void ad_spider_runp10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp10 ();
	QCPP_DONEG();
}
void ad_spider_runp11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp11 ();
	QCPP_DONEG();
}
void ad_spider_runp12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp12 ();
	QCPP_DONEG();
}
void ad_spider_runp13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_runp13 ();
	QCPP_DONEG();
}
void ad_spider_checkpause ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_checkpause (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_spider_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_run1 ();
	QCPP_DONEG();
}
void ad_spider_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_run2 ();
	QCPP_DONEG();
}
void ad_spider_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_run3 ();
	QCPP_DONEG();
}
void ad_spider_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_run4 ();
	QCPP_DONEG();
}
void ad_spider_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_run5 ();
	QCPP_DONEG();
}
void ad_spider_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_run6 ();
	QCPP_DONEG();
}
void ad_spider_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_run7 ();
	QCPP_DONEG();
}
void ad_spider_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_run8 ();
	QCPP_DONEG();
}
void ad_spider_slide1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_slide1 ();
	QCPP_DONEG();
}
void ad_spider_slide2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_slide2 ();
	QCPP_DONEG();
}
void ad_spider_slide3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_slide3 ();
	QCPP_DONEG();
}
void ad_spider_slide4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_slide4 ();
	QCPP_DONEG();
}
void ad_spider_slide5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_slide5 ();
	QCPP_DONEG();
}
void ad_spider_slide6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_slide6 ();
	QCPP_DONEG();
}
void ad_spider_slide7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_slide7 ();
	QCPP_DONEG();
}
void ad_spider_slide8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_slide8 ();
	QCPP_DONEG();
}
void ad_spider_spitacid ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spitacid (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_spider_spit1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit1 ();
	QCPP_DONEG();
}
void ad_spider_spit2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit2 ();
	QCPP_DONEG();
}
void ad_spider_spit3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit3 ();
	QCPP_DONEG();
}
void ad_spider_spit4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit4 ();
	QCPP_DONEG();
}
void ad_spider_spit5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit5 ();
	QCPP_DONEG();
}
void ad_spider_spit6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit6 ();
	QCPP_DONEG();
}
void ad_spider_spit7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit7 ();
	QCPP_DONEG();
}
void ad_spider_spit8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit8 ();
	QCPP_DONEG();
}
void ad_spider_spit9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit9 ();
	QCPP_DONEG();
}
void ad_spider_spit10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit10 ();
	QCPP_DONEG();
}
void ad_spider_spit11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit11 ();
	QCPP_DONEG();
}
void ad_spider_spit12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_spit12 ();
	QCPP_DONEG();
}
void ad_spider_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_melee ();
	QCPP_DONEG();
}
void ad_spider_bite1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite1 ();
	QCPP_DONEG();
}
void ad_spider_bite2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite2 ();
	QCPP_DONEG();
}
void ad_spider_bite3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite3 ();
	QCPP_DONEG();
}
void ad_spider_bite4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite4 ();
	QCPP_DONEG();
}
void ad_spider_bite5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite5 ();
	QCPP_DONEG();
}
void ad_spider_bite6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite6 ();
	QCPP_DONEG();
}
void ad_spider_bite7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite7 ();
	QCPP_DONEG();
}
void ad_spider_bite8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite8 ();
	QCPP_DONEG();
}
void ad_spider_bite9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite9 ();
	QCPP_DONEG();
}
void ad_spider_bite10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite10 ();
	QCPP_DONEG();
}
void ad_spider_bite11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite11 ();
	QCPP_DONEG();
}
void ad_spider_bite12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_bite12 ();
	QCPP_DONEG();
}
void ad_Spider_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_Spider_JumpTouch ();
	QCPP_DONEG();
}
void ad_spider_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_leap1 ();
	QCPP_DONEG();
}
void ad_spider_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_leap2 ();
	QCPP_DONEG();
}
void ad_spider_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_leap3 ();
	QCPP_DONEG();
}
void ad_spider_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_leap4 ();
	QCPP_DONEG();
}
void ad_spider_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_leap5 ();
	QCPP_DONEG();
}
void ad_spider_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_leap6 ();
	QCPP_DONEG();
}
void ad_spider_leap7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_leap7 ();
	QCPP_DONEG();
}
void ad_spider_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_leap8 ();
	QCPP_DONEG();
}
void ad_spider_leap9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_leap9 ();
	QCPP_DONEG();
}
void ad_spider_leap10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_leap10 ();
	QCPP_DONEG();
}
void ad_spider_idleup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup1 ();
	QCPP_DONEG();
}
void ad_spider_idleup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup2 ();
	QCPP_DONEG();
}
void ad_spider_idleup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup3 ();
	QCPP_DONEG();
}
void ad_spider_idleup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup4 ();
	QCPP_DONEG();
}
void ad_spider_idleup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup5 ();
	QCPP_DONEG();
}
void ad_spider_idleup6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup6 ();
	QCPP_DONEG();
}
void ad_spider_idleup7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup7 ();
	QCPP_DONEG();
}
void ad_spider_idleup8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup8 ();
	QCPP_DONEG();
}
void ad_spider_idleup9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup9 ();
	QCPP_DONEG();
}
void ad_spider_idleup10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup10 ();
	QCPP_DONEG();
}
void ad_spider_idleup11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup11 ();
	QCPP_DONEG();
}
void ad_spider_idleup12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup12 ();
	QCPP_DONEG();
}
void ad_spider_idleup13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_idleup13 ();
	QCPP_DONEG();
}
void ad_spider_droptouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_droptouch ();
	QCPP_DONEG();
}
void ad_spider_drop1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_drop1 ();
	QCPP_DONEG();
}
void ad_spider_drop2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_drop2 ();
	QCPP_DONEG();
}
void ad_spider_drop3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_drop3 ();
	QCPP_DONEG();
}
void ad_spider_drop4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_drop4 ();
	QCPP_DONEG();
}
void ad_spider_drop5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_drop5 ();
	QCPP_DONEG();
}
void ad_spider_drop6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_drop6 ();
	QCPP_DONEG();
}
void ad_spider_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_wakeup ();
	QCPP_DONEG();
}
void ad_spider_growangle ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_growangle ();
	QCPP_DONEG();
}
void ad_spider_grow1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow1 ();
	QCPP_DONEG();
}
void ad_spider_grow2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow2 ();
	QCPP_DONEG();
}
void ad_spider_grow3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow3 ();
	QCPP_DONEG();
}
void ad_spider_grow4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow4 ();
	QCPP_DONEG();
}
void ad_spider_grow5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow5 ();
	QCPP_DONEG();
}
void ad_spider_grow6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow6 ();
	QCPP_DONEG();
}
void ad_spider_grow7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow7 ();
	QCPP_DONEG();
}
void ad_spider_grow8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow8 ();
	QCPP_DONEG();
}
void ad_spider_grow9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow9 ();
	QCPP_DONEG();
}
void ad_spider_grow10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow10 ();
	QCPP_DONEG();
}
void ad_spider_grow ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_grow ();
	QCPP_DONEG();
}
void ad_spider_paind1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_paind1 ();
	QCPP_DONEG();
}
void ad_spider_paind2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_paind2 ();
	QCPP_DONEG();
}
void ad_spider_paind3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_paind3 ();
	QCPP_DONEG();
}
void ad_spider_paind4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_paind4 ();
	QCPP_DONEG();
}
void ad_spider_paind5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_paind5 ();
	QCPP_DONEG();
}
void ad_spider_painu1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_painu1 ();
	QCPP_DONEG();
}
void ad_spider_painu2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_painu2 ();
	QCPP_DONEG();
}
void ad_spider_painu3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_painu3 ();
	QCPP_DONEG();
}
void ad_spider_painu4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_painu4 ();
	QCPP_DONEG();
}
void ad_spider_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_spider_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die1 ();
	QCPP_DONEG();
}
void ad_spider_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die2 ();
	QCPP_DONEG();
}
void ad_spider_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die3 ();
	QCPP_DONEG();
}
void ad_spider_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die4 ();
	QCPP_DONEG();
}
void ad_spider_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die5 ();
	QCPP_DONEG();
}
void ad_spider_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die6 ();
	QCPP_DONEG();
}
void ad_spider_die7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die7 ();
	QCPP_DONEG();
}
void ad_spider_die8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die8 ();
	QCPP_DONEG();
}
void ad_spider_die9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die9 ();
	QCPP_DONEG();
}
void ad_spider_die10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die10 ();
	QCPP_DONEG();
}
void ad_spider_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_spider_die ();
	QCPP_DONEG();
}
void ad_monster_spider ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_spider ();
	QCPP_DONEG();
}
void ad_monster_wraithminion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_wraithminion ();
	QCPP_DONEG();
}
void ad_setup_spider ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_spider ();
	QCPP_DONEG();
}
void ad_minion_spider ()
{
	float *const qg = qcvm->globals;
	qc::ad_minion_spider (QV(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
