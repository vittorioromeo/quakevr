// ad_mon_voreling.cpp -- the game code of QuakeC's ad/ad_mon_voreling.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/ad_mon_voreling.h"
#include "decls/ad.h"
#include "decls/ad_ai.h"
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
constexpr int ad_gib1mdl = 3781;
constexpr int ad_idle_sound = 3507;
constexpr int ad_pain_sound = 3495;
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
constexpr int ad_poisonous = 3098;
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

// ad/ad_mon_voreling.qc:40
void ad_voreling_idle1 ()
{
	QCPP_ENTERF(17566, 2);
	// void() ad_voreling_idle1 =[ $idle1, ad_voreling_idle2 ] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(0.0f, G->ad_voreling_idle2);
	QCPP_CALL(586790, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(586791, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:41
void ad_voreling_idle2 ()
{
	QCPP_ENTERF(17567, 2);
	// void() ad_voreling_idle2 =[ $idle2, ad_voreling_idle3 ] {ad_ai_stand();};
	QCPP_STATE(1.0f, G->ad_voreling_idle3);
	QCPP_CALL(586794, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:42
void ad_voreling_idle3 ()
{
	QCPP_ENTERF(17568, 2);
	// void() ad_voreling_idle3 =[ $idle3, ad_voreling_idle4 ] {ad_ai_stand();};
	QCPP_STATE(2.0f, G->ad_voreling_idle4);
	QCPP_CALL(586797, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:43
void ad_voreling_idle4 ()
{
	QCPP_ENTERF(17569, 2);
	// void() ad_voreling_idle4 =[ $idle4, ad_voreling_idle5 ] {ad_ai_stand();};
	QCPP_STATE(3.0f, G->ad_voreling_idle5);
	QCPP_CALL(586800, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:44
void ad_voreling_idle5 ()
{
	QCPP_ENTERF(17570, 2);
	// void() ad_voreling_idle5 =[ $idle5, ad_voreling_idle6 ] {ad_ai_stand();};
	QCPP_STATE(4.0f, G->ad_voreling_idle6);
	QCPP_CALL(586803, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:45
void ad_voreling_idle6 ()
{
	QCPP_ENTERF(17571, 2);
	// void() ad_voreling_idle6 =[ $idle6, ad_voreling_idle7 ] {ad_ai_stand();};
	QCPP_STATE(5.0f, G->ad_voreling_idle7);
	QCPP_CALL(586806, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:46
void ad_voreling_idle7 ()
{
	QCPP_ENTERF(17572, 2);
	// void() ad_voreling_idle7 =[ $idle7, ad_voreling_idle8 ] {ad_ai_stand();};
	QCPP_STATE(6.0f, G->ad_voreling_idle8);
	QCPP_CALL(586809, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:47
void ad_voreling_idle8 ()
{
	QCPP_ENTERF(17573, 2);
	// void() ad_voreling_idle8 =[ $idle8, ad_voreling_idle9 ] {ad_ai_stand();};
	QCPP_STATE(7.0f, G->ad_voreling_idle9);
	QCPP_CALL(586812, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:48
void ad_voreling_idle9 ()
{
	QCPP_ENTERF(17574, 2);
	// void() ad_voreling_idle9 =[ $idle9, ad_voreling_idle10 ] {ad_ai_stand();};
	QCPP_STATE(8.0f, G->ad_voreling_idle10);
	QCPP_CALL(586815, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:49
void ad_voreling_idle10 ()
{
	QCPP_ENTERF(17575, 2);
	// void() ad_voreling_idle10 =[ $idle10,ad_voreling_idle11 ] {ad_ai_stand();};
	QCPP_STATE(9.0f, G->ad_voreling_idle11);
	QCPP_CALL(586818, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:50
void ad_voreling_idle11 ()
{
	QCPP_ENTERF(17576, 2);
	// void() ad_voreling_idle11 =[ $idle11,ad_voreling_idle12 ] {ad_ai_stand();};
	QCPP_STATE(10.0f, G->ad_voreling_idle12);
	QCPP_CALL(586821, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:51
void ad_voreling_idle12 ()
{
	QCPP_ENTERF(17577, 2);
	// void() ad_voreling_idle12 =[ $idle12,ad_voreling_idle13 ] {ad_ai_stand();};
	QCPP_STATE(11.0f, G->ad_voreling_idle13);
	QCPP_CALL(586824, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:52
void ad_voreling_idle13 ()
{
	QCPP_ENTERF(17578, 2);
	// void() ad_voreling_idle13 =[ $idle13,ad_voreling_idle1 ] {ad_ai_stand();};
	QCPP_STATE(12.0f, G->ad_voreling_idle1);
	QCPP_CALL(586827, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:55
void ad_voreling_walk1 ()
{
	QCPP_ENTERF(17579, 2);
	// void() ad_voreling_walk1 =[ $walk1, ad_voreling_walk2 ] {ad_monster_idle_sound();ad_ai_walk(4);};
	QCPP_STATE(34.0f, G->ad_voreling_walk2);
	QCPP_CALL(586830, 0, qct::ad_monster_idle_sound);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(586832, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:56
void ad_voreling_walk2 ()
{
	QCPP_ENTERF(17580, 3);
	// void() ad_voreling_walk2 =[ $walk2, ad_voreling_walk3 ] {ad_monster_footstep(ad_FALSE); ad_ai_walk(3);};
	QCPP_STATE(35.0f, G->ad_voreling_walk3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(586836, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(586838, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:57
void ad_voreling_walk3 ()
{
	QCPP_ENTERF(17581, 3);
	// void() ad_voreling_walk3 =[ $walk3, ad_voreling_walk4 ] {ad_ai_walk(4);};
	QCPP_STATE(36.0f, G->ad_voreling_walk4);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(586842, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:58
void ad_voreling_walk4 ()
{
	QCPP_ENTERF(17582, 3);
	// void() ad_voreling_walk4 =[ $walk4, ad_voreling_walk5 ] {ad_ai_walk(5);};
	QCPP_STATE(37.0f, G->ad_voreling_walk5);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(586846, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:59
void ad_voreling_walk5 ()
{
	QCPP_ENTERF(17583, 3);
	// void() ad_voreling_walk5 =[ $walk5, ad_voreling_walk1 ] {ad_ai_walk(5);};
	QCPP_STATE(38.0f, G->ad_voreling_walk1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(586850, 1, qct::ad_ai_walk);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:63
void ad_voreling_runpause ()
{
	QCPP_ENTERF(17584, 2);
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
	QSETF(G->self, fld::ad_enemydist, 586867, F(OFS_RETURN));
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) self.ad_th_run();
	if (E(G->self)->ad_enemydist < G->VR_HANDGUARD_MAIN_)
	{
		QCALLD(E(G->self)->ad_th_run);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:75
void ad_voreling_runp1 ()
{
	QCPP_ENTERF(17585, 2);
	// void() ad_voreling_runp1 =[ $idle1, ad_voreling_runp2 ] {ad_voreling_runpause();};
	QCPP_STATE(0.0f, G->ad_voreling_runp2);
	QCPP_CALL(586876, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:76
void ad_voreling_runp2 ()
{
	QCPP_ENTERF(17586, 2);
	// void() ad_voreling_runp2 =[ $idle2, ad_voreling_runp3 ] {ad_voreling_runpause();};
	QCPP_STATE(1.0f, G->ad_voreling_runp3);
	QCPP_CALL(586879, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:77
void ad_voreling_runp3 ()
{
	QCPP_ENTERF(17587, 2);
	// void() ad_voreling_runp3 =[ $idle3, ad_voreling_runp4 ] {ad_voreling_runpause();};
	QCPP_STATE(2.0f, G->ad_voreling_runp4);
	QCPP_CALL(586882, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:78
void ad_voreling_runp4 ()
{
	QCPP_ENTERF(17588, 2);
	// void() ad_voreling_runp4 =[ $idle4, ad_voreling_runp5 ] {ad_voreling_runpause();};
	QCPP_STATE(3.0f, G->ad_voreling_runp5);
	QCPP_CALL(586885, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:79
void ad_voreling_runp5 ()
{
	QCPP_ENTERF(17589, 2);
	// void() ad_voreling_runp5 =[ $idle5, ad_voreling_runp6 ] {ad_voreling_runpause();};
	QCPP_STATE(4.0f, G->ad_voreling_runp6);
	QCPP_CALL(586888, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:80
void ad_voreling_runp6 ()
{
	QCPP_ENTERF(17590, 2);
	// void() ad_voreling_runp6 =[ $idle6, ad_voreling_runp7 ] {ad_voreling_runpause();};
	QCPP_STATE(5.0f, G->ad_voreling_runp7);
	QCPP_CALL(586891, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:81
void ad_voreling_runp7 ()
{
	QCPP_ENTERF(17591, 2);
	// void() ad_voreling_runp7 =[ $idle7, ad_voreling_runp8 ] {ad_voreling_runpause();};
	QCPP_STATE(6.0f, G->ad_voreling_runp8);
	QCPP_CALL(586894, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:82
void ad_voreling_runp8 ()
{
	QCPP_ENTERF(17592, 2);
	// void() ad_voreling_runp8 =[ $idle8, ad_voreling_runp9 ] {ad_voreling_runpause();};
	QCPP_STATE(7.0f, G->ad_voreling_runp9);
	QCPP_CALL(586897, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:83
void ad_voreling_runp9 ()
{
	QCPP_ENTERF(17593, 2);
	// void() ad_voreling_runp9 =[ $idle9, ad_voreling_runp10 ] {ad_voreling_runpause();};
	QCPP_STATE(8.0f, G->ad_voreling_runp10);
	QCPP_CALL(586900, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:84
void ad_voreling_runp10 ()
{
	QCPP_ENTERF(17594, 2);
	// void() ad_voreling_runp10 =[ $idle10,ad_voreling_runp11 ] {ad_voreling_runpause();};
	QCPP_STATE(9.0f, G->ad_voreling_runp11);
	QCPP_CALL(586903, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:85
void ad_voreling_runp11 ()
{
	QCPP_ENTERF(17595, 2);
	// void() ad_voreling_runp11 =[ $idle11,ad_voreling_runp12 ] {ad_voreling_runpause();};
	QCPP_STATE(10.0f, G->ad_voreling_runp12);
	QCPP_CALL(586906, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:86
void ad_voreling_runp12 ()
{
	QCPP_ENTERF(17596, 2);
	// void() ad_voreling_runp12 =[ $idle12,ad_voreling_runp13 ] {ad_voreling_runpause();};
	QCPP_STATE(11.0f, G->ad_voreling_runp13);
	QCPP_CALL(586909, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:87
void ad_voreling_runp13 ()
{
	QCPP_ENTERF(17597, 2);
	// void() ad_voreling_runp13 =[ $idle13,ad_voreling_runp1 ] {ad_voreling_runpause();};
	QCPP_STATE(12.0f, G->ad_voreling_runp1);
	QCPP_CALL(586912, 0, qct::ad_voreling_runpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:91
void ad_voreling_checkpause (float ad_dist)
{
	QCPP_ENTERF(17598, 2);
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
	t1 = QCPP_ADDRESS(G->self, fld::ad_movespeed, 586923);
	QCPP_STOREP(t1, QI(E(G->self)->ad_movespeed + 1.0f));
	// ad_ai_run(ad_dist + self.ad_movespeed);
	qc::ad_ai_run(ad_dist + E(G->self)->ad_movespeed);
	// if (self.ad_enemydist < ad_MONAI_RUNPAUSE) return; // Too close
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
		QSETF(G->self, fld::jump_flag, 586941, G->time + F(OFS_RETURN));
		// self.think = ad_voreling_runp1;
		QSETI(G->self, fld::think, 586943, G->ad_voreling_runp1);
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:110
void ad_voreling_run1 ()
{
	QCPP_ENTERF(17599, 4);
	// void() ad_voreling_run1 =[ $run1, ad_voreling_run2 ] {self.ad_movespeed = 0;
	QCPP_STATE(39.0f, G->ad_voreling_run2);
	QSETF(G->self, fld::ad_movespeed, 586947, 0.0f);
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// ad_voreling_checkpause(8);
	qc::ad_voreling_checkpause(8.0f);
	// ad_ai_resetangles();
	qc::ad_ai_resetangles();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:117
void ad_voreling_run2 ()
{
	QCPP_ENTERF(17600, 3);
	// void() ad_voreling_run2 =[ $run2, ad_voreling_run3 ] {ad_monster_footstep(ad_FALSE); ad_voreling_checkpause(6);};
	QCPP_STATE(40.0f, G->ad_voreling_run3);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(586956, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(586958, 1, qct::ad_voreling_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:118
void ad_voreling_run3 ()
{
	QCPP_ENTERF(17601, 3);
	// void() ad_voreling_run3 =[ $run3, ad_voreling_run4 ] {ad_voreling_checkpause(8);};
	QCPP_STATE(41.0f, G->ad_voreling_run4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(586962, 1, qct::ad_voreling_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:119
void ad_voreling_run4 ()
{
	QCPP_ENTERF(17602, 3);
	// void() ad_voreling_run4 =[ $run4, ad_voreling_run5 ] {ad_voreling_checkpause(10);};
	QCPP_STATE(42.0f, G->ad_voreling_run5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(586966, 1, qct::ad_voreling_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:120
void ad_voreling_run5 ()
{
	QCPP_ENTERF(17603, 3);
	// void() ad_voreling_run5 =[ $run1, ad_voreling_run6 ] {ad_voreling_checkpause(8);};
	QCPP_STATE(39.0f, G->ad_voreling_run6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(586970, 1, qct::ad_voreling_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:121
void ad_voreling_run6 ()
{
	QCPP_ENTERF(17604, 3);
	// void() ad_voreling_run6 =[ $run2, ad_voreling_run7 ] {ad_monster_footstep(ad_FALSE); ad_voreling_checkpause(6);};
	QCPP_STATE(40.0f, G->ad_voreling_run7);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(586974, 1, qct::ad_monster_footstep);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(586976, 1, qct::ad_voreling_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:122
void ad_voreling_run7 ()
{
	QCPP_ENTERF(17605, 3);
	// void() ad_voreling_run7 =[ $run3, ad_voreling_run8 ] {ad_voreling_checkpause(8);};
	QCPP_STATE(41.0f, G->ad_voreling_run8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(586980, 1, qct::ad_voreling_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:123
void ad_voreling_run8 ()
{
	QCPP_ENTERF(17606, 3);
	// void() ad_voreling_run8 =[ $run4, ad_voreling_run1 ] {ad_voreling_checkpause(10);};
	QCPP_STATE(42.0f, G->ad_voreling_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(586984, 1, qct::ad_voreling_checkpause);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:126
void ad_voreling_slide1 ()
{
	QCPP_ENTERF(17607, 3);
	// void() ad_voreling_slide1 =[ $walk1,  ad_voreling_slide2 ] {ad_ai_run_slide(6); ad_monster_idle_sound();};
	QCPP_STATE(34.0f, G->ad_voreling_slide2);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(586988, 1, qct::ad_ai_run_slide);
	QCPP_CALL(586989, 0, qct::ad_monster_idle_sound);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:127
void ad_voreling_slide2 ()
{
	QCPP_ENTERF(17608, 3);
	// void() ad_voreling_slide2 =[ $walk2,  ad_voreling_slide3 ] {ad_ai_run_slide(4);};
	QCPP_STATE(35.0f, G->ad_voreling_slide3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(586993, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:128
void ad_voreling_slide3 ()
{
	QCPP_ENTERF(17609, 3);
	// void() ad_voreling_slide3 =[ $walk3,  ad_voreling_slide4 ] {ad_ai_run_slide(6);};
	QCPP_STATE(36.0f, G->ad_voreling_slide4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(586997, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:129
void ad_voreling_slide4 ()
{
	QCPP_ENTERF(17610, 3);
	// void() ad_voreling_slide4 =[ $walk4,  ad_voreling_slide5 ] {ad_ai_run_slide(4);};
	QCPP_STATE(37.0f, G->ad_voreling_slide5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(587001, 1, qct::ad_ai_run_slide);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:130
void ad_voreling_slide5 ()
{
	QCPP_ENTERF(17611, 3);
	// void() ad_voreling_slide5 =[ $walk5,  ad_voreling_run1 ] {ad_ai_run(4);};
	QCPP_STATE(38.0f, G->ad_voreling_run1);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(587005, 1, qct::ad_ai_run);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:136
void ad_voreling_spitacid (float ad_sideang)
{
	QCPP_ENTERF(17612, 2);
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
	QSETF(G->self, fld::effects, 587016, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// if (ad_sideang < 0) sound (self, ad_CHAN_WEAPON, "voreling/hiss2.wav", 1, ad_ATTN_NORM);
	if (ad_sideang < 0.0f)
	{
		qc::sound(G->self, G->TRUE_, QSTR(69603, "voreling/hiss2.wav"), 1.0f, G->TRUE_);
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
	// ad_dir = (v_forward + v_right * ad_sideang) * ad_SPEED_VORELING;
	ad_dir = (G->v_forward + (G->v_right * ad_sideang)) * G->VR_TRAILER_CLEAN_RADIUS_;
	// ad_avel = ad_vecrand(100,200,ad_FALSE);
	ad_avel = qc::ad_vecrand(100.0f, 200.0f, G->cVR_OffHand);
	// ad_Launch_Grenade(ad_org, ad_dir, ad_avel, ad_CT_PROJ_VORE);
	qc::ad_Launch_Grenade(ad_org, ad_dir, ad_avel, G->ad_CT_PROJ_VORE);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:161
void ad_voreling_spit1 ()
{
	QCPP_ENTERF(17613, 2);
	// void() ad_voreling_spit1 = [ $pain1, ad_voreling_spit2 ] {ad_ai_face();
	QCPP_STATE(56.0f, G->ad_voreling_spit2);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(ad_ELEV_DEFAULT, self.origin, self.enemy.origin, ad_SPEED_VORELING); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(G->IID_LAVA_NAILGUN_, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	QSETF(G->self, fld::ad_attack_elev, 587063, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:163
void ad_voreling_spit2 ()
{
	QCPP_ENTERF(17614, 2);
	// void() ad_voreling_spit2 = [ $pain2, ad_voreling_spit3 ] {ad_ai_face();
	QCPP_STATE(57.0f, G->ad_voreling_spit3);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_VORELING); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	QSETF(G->self, fld::ad_attack_elev, 587074, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:165
void ad_voreling_spit3 ()
{
	QCPP_ENTERF(17615, 2);
	// void() ad_voreling_spit3 = [ $bite1, ad_voreling_spit4 ] {ad_ai_face();
	QCPP_STATE(49.0f, G->ad_voreling_spit4);
	qc::ad_ai_face();
	// self.ad_attack_elev = ad_SUB_Elevation(self.ad_attack_elev, self.origin, self.enemy.origin, ad_SPEED_VORELING); };
	F(OFS_RETURN) = qc::ad_SUB_Elevation(E(G->self)->ad_attack_elev, E(G->self)->origin, E(E(G->self)->enemy)->origin, G->VR_TRAILER_CLEAN_RADIUS_);
	QSETF(G->self, fld::ad_attack_elev, 587085, F(OFS_RETURN));
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:167
void ad_voreling_spit4 ()
{
	QCPP_ENTERF(17616, 4);
	bool t0;
	// void() ad_voreling_spit4 = [ $bite2, ad_voreling_spit5 ] {
	QCPP_STATE(50.0f, G->ad_voreling_spit5);
	// if (VR_AimCone_Wait(ad_voreling_spit4, VR_AIM_WIDE)) return; // AD support: aim cone: far off its facing it waits, turning (vr_aimcone.qc)
	t0 = qc::VR_AimCone_Wait(G->ad_voreling_spit4, G->VR_ATT_DAGGER_) != 0.0f;
	if (t0)
	{
		QCPP_LEAVE(); return;
	}
	// ad_voreling_spitacid(-0.1);};
	qc::ad_voreling_spitacid(-0.100000001f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:170
void ad_voreling_spit5 ()
{
	QCPP_ENTERF(17617, 3);
	// void() ad_voreling_spit5 = [ $bite3, ad_voreling_spit6 ] {ad_voreling_spitacid(0);};
	QCPP_STATE(51.0f, G->ad_voreling_spit6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(587100, 1, qct::ad_voreling_spitacid);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:171
void ad_voreling_spit6 ()
{
	QCPP_ENTERF(17618, 3);
	// void() ad_voreling_spit6 = [ $bite4, ad_voreling_spit7 ] {ad_voreling_spitacid(0.1);};
	QCPP_STATE(52.0f, G->ad_voreling_spit7);
	F(OFS_PARM0) = 0.100000001f;
	QCPP_CALL(587104, 1, qct::ad_voreling_spitacid);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:172
void ad_voreling_spit7 ()
{
	QCPP_ENTERF(17619, 2);
	// void() ad_voreling_spit7 = [ $bite5, ad_voreling_spit8 ] {};
	QCPP_STATE(53.0f, G->ad_voreling_spit8);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:173
void ad_voreling_spit8 ()
{
	QCPP_ENTERF(17620, 2);
	// void() ad_voreling_spit8 = [ $bite6, ad_voreling_spit9 ] {};
	QCPP_STATE(54.0f, G->ad_voreling_spit9);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:174
void ad_voreling_spit9 ()
{
	QCPP_ENTERF(17621, 2);
	// void() ad_voreling_spit9 = [ $bite7, ad_voreling_run1 ] {};
	QCPP_STATE(55.0f, G->ad_voreling_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:180
void ad_voreling_melee ()
{
	QCPP_ENTERF(17622, 2);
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
	// ad_ai_charge(10);          // Get closer for extra bite
	qc::ad_ai_charge(10.0f);
	// ad_ai_damagebreakable(10);        // Damage any breakables
	qc::ad_ai_damagebreakable(10.0f);
	// if (!VR_MeleeBlow(ad_ai_checkmelee(ad_MONAI_MELEEVORELING,ad_FALSE), ad_FALSE, ad_FALSE)) return; // Too far away // AD support: reach and melee arc (fight.qc V
	F(OFS_PARM0) = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	F(OFS_PARM1) = G->cVR_OffHand;
	F(OFS_PARM2) = G->cVR_OffHand;
	QCPP_CALL(587129, 3, qct::VR_MeleeBlow);
	if (!QI(F(OFS_RETURN)))
	{
		QCPP_LEAVE(); return;
	}
	// if (!self.enemy.takedamage) return;
	if (!QI(E(E(G->self)->enemy)->takedamage))
	{
		QCPP_LEAVE(); return;
	}
	// if (random() < 0.5) sound(self, ad_CHAN_VOICE, "voreling/attackmunch.wav", ad_TRUE, ad_TRUE);
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69604, "voreling/attackmunch.wav"), G->TRUE_, G->TRUE_);
		// else sound(self, ad_CHAN_VOICE, "voreling/attacktear.wav", ad_TRUE, ad_TRUE);
	}
	else
	{
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69605, "voreling/attacktear.wav"), G->TRUE_, G->TRUE_);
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

// ad/ad_mon_voreling.qc:206
void ad_voreling_bite1 ()
{
	QCPP_ENTERF(17623, 2);
	// void() ad_voreling_bite1 =[ $bite1, ad_voreling_bite2 ] {ad_ai_face();};
	QCPP_STATE(49.0f, G->ad_voreling_bite2);
	QCPP_CALL(587176, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:208
void ad_voreling_bite2 ()
{
	QCPP_ENTERF(17624, 2);
	// void() ad_voreling_bite2 =[ $bite2, ad_voreling_bite3 ] {ad_ai_face();};
	QCPP_STATE(50.0f, G->ad_voreling_bite3);
	QCPP_CALL(587179, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:209
void ad_voreling_bite3 ()
{
	QCPP_ENTERF(17625, 2);
	// void() ad_voreling_bite3 =[ $bite3, ad_voreling_bite4 ] {ad_ai_face();};
	QCPP_STATE(51.0f, G->ad_voreling_bite4);
	QCPP_CALL(587182, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:210
void ad_voreling_bite4 ()
{
	QCPP_ENTERF(17626, 2);
	// void() ad_voreling_bite4 = [ $bite4, ad_voreling_bite5 ] {ad_voreling_melee();};
	QCPP_STATE(52.0f, G->ad_voreling_bite5);
	QCPP_CALL(587185, 0, qct::ad_voreling_melee);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:211
void ad_voreling_bite5 ()
{
	QCPP_ENTERF(17627, 2);
	// void() ad_voreling_bite5 = [ $bite5, ad_voreling_bite6 ] {};
	QCPP_STATE(53.0f, G->ad_voreling_bite6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:212
void ad_voreling_bite6 ()
{
	QCPP_ENTERF(17628, 4);
	float t0, t1;
	// void() ad_voreling_bite6 =[ $bite6, ad_voreling_bite7 ] {
	QCPP_STATE(54.0f, G->ad_voreling_bite7);
	// if (ad_ai_checkmelee(ad_MONAI_MELEEVORELING,ad_FALSE) && self.enemy.health > 0) self.think = ad_voreling_bite2;};
	t0 = qc::ad_ai_checkmelee(G->VR_MELEE_TIPJUMP_, G->cVR_OffHand);
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		t1 = E(E(G->self)->enemy)->health > 0.0f;
	}
	if (t0 && t1)
	{
		QSETI(G->self, fld::think, 587201, G->ad_voreling_bite2);
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:215
void ad_voreling_bite7 ()
{
	QCPP_ENTERF(17629, 2);
	// void() ad_voreling_bite7 =[ $bite7, ad_voreling_run1 ] {};
	QCPP_STATE(55.0f, G->ad_voreling_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:221
void ad_Voreling_JumpTouch ()
{
	QCPP_ENTERF(17630, 3);
	float ad_ldmg, t0;
	// if (self.health <= 0) return;
	if (E(G->self)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// ad_ai_jumpbreakable(20);   // Damage any breakables
	qc::ad_ai_jumpbreakable(20.0f);
	// self.touch = ad_SUB_Null;   // No more touching
	QSETI(G->self, fld::touch, 587212, G->ad_SUB_Null);
	// self.count = self.count + 1; // Total amount of touch jumps
	QSETF(G->self, fld::count, 587216, E(G->self)->count + 1.0f);
	// self.think = self.ad_th_jumpexit; // Exit frame
	QSETI(G->self, fld::think, 587219, E(G->self)->ad_th_jumpexit);
	// self.ad_jumptouch = other;   // Keep track of touch target
	QSETI(G->self, fld::ad_jumptouch, 587221, G->other);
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
			// ad_spawn_touchblood (self, self.enemy, ad_ldmg*3);
			qc::ad_spawn_touchblood(G->self, QI(QF(E(G->self)->enemy)), ad_ldmg * 3.0f);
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
				QSETI(G->self, fld::think, 587263, E(G->self)->ad_th_jump);
			}
			// self.nextthink = time + 0.1;
		}
	}
	QSETF(G->self, fld::nextthink, 587266, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:257
void ad_voreling_leap1 ()
{
	QCPP_ENTERF(17631, 2);
	// void() ad_voreling_leap1 =[ $jump1, ad_voreling_leap2 ] {ad_ai_face();
	QCPP_STATE(43.0f, G->ad_voreling_leap2);
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	QSETF(G->self, fld::jump_flag, 587272, G->time + G->VR_ATT_DAGGER_);
	// ad_monster_idle_sound();
	qc::ad_monster_idle_sound();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:261
void ad_voreling_leap2 ()
{
	QCPP_ENTERF(17632, 2);
	// void() ad_voreling_leap2 =[ $jump2, ad_voreling_leap3 ] {ad_ai_face();};
	QCPP_STATE(44.0f, G->ad_voreling_leap3);
	QCPP_CALL(587277, 0, qct::ad_ai_face);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:262
void ad_voreling_leap3 ()
{
	QCPP_ENTERF(17633, 2);
	float t0;
	glm::vec3 v0;
	// void() ad_voreling_leap3 =[ $jump3, ad_voreling_leap4 ] {
	QCPP_STATE(45.0f, G->ad_voreling_leap4);
	// ad_ai_face();
	qc::ad_ai_face();
	// self.jump_flag = time + ad_MONAI_JUMPTIMEOUT; // Stop jumping so much
	QSETF(G->self, fld::jump_flag, 587282, G->time + G->VR_ATT_DAGGER_);
	// self.touch = ad_Voreling_JumpTouch;
	QSETI(G->self, fld::touch, 587284, G->ad_Voreling_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = (v_forward*self.ad_jumpdist_x) + ('0 0 1'*self.ad_jumpdist_z);
	v0 = G->v_forward * E(G->self)->ad_jumpdist.x;
	v0 = v0 + (glm::vec3(0.0f, 0.0f, 1.0f) * E(G->self)->ad_jumpdist.z);
	QSETV3(G->self, fld::velocity, 587293, v0);
	// self.origin_z = self.origin_z + 4;
	QSETF(G->self, fld::origin_z, 587297, E(G->self)->origin.z + 4.0f);
	// self.flags = self.flags - (self.flags & ad_FL_ONGROUND);
	t0 = E(G->self)->flags - (float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_);
	QSETF(G->self, fld::flags, 587303, t0);
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 587306, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:274
void ad_voreling_leap4 ()
{
	QCPP_ENTERF(17634, 2);
	// void() ad_voreling_leap4 =[ $jump4, ad_voreling_leap5 ] {};
	QCPP_STATE(46.0f, G->ad_voreling_leap5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:275
void ad_voreling_leap5 ()
{
	QCPP_ENTERF(17635, 2);
	// void() ad_voreling_leap5 =[ $jump5, ad_voreling_leap6 ] {};
	QCPP_STATE(47.0f, G->ad_voreling_leap6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:276
void ad_voreling_leap6 ()
{
	QCPP_ENTERF(17636, 3);
	float t0, t1;
	// void() ad_voreling_leap6 =[ $jump6, ad_voreling_leap7 ] {
	QCPP_STATE(48.0f, G->ad_voreling_leap7);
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
		QSETF(G->self, fld::ideal_yaw, 587326, t0);
		// self.think = ad_voreling_leap3;
		QSETI(G->self, fld::think, 587328, G->ad_voreling_leap3);
	}
	// self.oldorigin = self.origin;
	QSETV3(G->self, fld::oldorigin, 587331, E(G->self)->origin);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:285
void ad_voreling_leap7 ()
{
	QCPP_ENTERF(17637, 3);
	// void() ad_voreling_leap7 =[ $jump3, ad_voreling_leap8 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(45.0f, G->ad_voreling_leap8);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(587336, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:286
void ad_voreling_leap8 ()
{
	QCPP_ENTERF(17638, 3);
	// void() ad_voreling_leap8 =[ $jump2, ad_voreling_leap9 ] {ad_monster_footstep(ad_FALSE);};
	QCPP_STATE(44.0f, G->ad_voreling_leap9);
	F(OFS_PARM0) = G->cVR_OffHand;
	QCPP_CALL(587340, 1, qct::ad_monster_footstep);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:287
void ad_voreling_leap9 ()
{
	QCPP_ENTERF(17639, 2);
	// void() ad_voreling_leap9 =[ $jump1, ad_voreling_run1 ] {ad_ai_resetangles();};
	QCPP_STATE(43.0f, G->ad_voreling_run1);
	QCPP_CALL(587343, 0, qct::ad_ai_resetangles);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:292
void ad_voreling_idleup1 ()
{
	QCPP_ENTERF(17640, 2);
	// void() ad_voreling_idleup1 =[ $idleup1, ad_voreling_idleup2] {ad_monster_idle_sound();ad_ai_stand();};
	QCPP_STATE(13.0f, G->ad_voreling_idleup2);
	QCPP_CALL(587346, 0, qct::ad_monster_idle_sound);
	QCPP_CALL(587347, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:293
void ad_voreling_idleup2 ()
{
	QCPP_ENTERF(17641, 2);
	// void() ad_voreling_idleup2 =[ $idleup2, ad_voreling_idleup3] {ad_ai_stand();};
	QCPP_STATE(14.0f, G->ad_voreling_idleup3);
	QCPP_CALL(587350, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:294
void ad_voreling_idleup3 ()
{
	QCPP_ENTERF(17642, 2);
	// void() ad_voreling_idleup3 =[ $idleup3, ad_voreling_idleup4] {ad_ai_stand();};
	QCPP_STATE(15.0f, G->ad_voreling_idleup4);
	QCPP_CALL(587353, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:295
void ad_voreling_idleup4 ()
{
	QCPP_ENTERF(17643, 2);
	// void() ad_voreling_idleup4 =[ $idleup4, ad_voreling_idleup5] {ad_ai_stand();};
	QCPP_STATE(16.0f, G->ad_voreling_idleup5);
	QCPP_CALL(587356, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:296
void ad_voreling_idleup5 ()
{
	QCPP_ENTERF(17644, 2);
	// void() ad_voreling_idleup5 =[ $idleup5, ad_voreling_idleup6] {ad_ai_stand();};
	QCPP_STATE(17.0f, G->ad_voreling_idleup6);
	QCPP_CALL(587359, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:297
void ad_voreling_idleup6 ()
{
	QCPP_ENTERF(17645, 2);
	// void() ad_voreling_idleup6 =[ $idleup6, ad_voreling_idleup1] {ad_ai_stand();};
	QCPP_STATE(18.0f, G->ad_voreling_idleup1);
	QCPP_CALL(587362, 0, qct::ad_ai_stand);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:301
void ad_voreling_droptouch ()
{
	QCPP_ENTERF(17646, 2);
	float t0;
	// if (!checkbottom(self)) {
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & ad_FL_ONGROUND) {
		if ((float)((int)E(G->self)->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.flags = self.flags - ad_FL_ONGROUND;
			QSETF(G->self, fld::flags, 587374, E(G->self)->flags - G->FL_ONGROUND_);
			// self.origin_z = self.origin_z + 8;
			QSETF(G->self, fld::origin_z, 587378, E(G->self)->origin.z + 8.0f);
			// setorigin(self, self.origin); // raise up
			QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
			// self.ad_attack_timer = time + 1; // reset timer
			QSETF(G->self, fld::ad_attack_timer, 587384, G->time + 1.0f);
			// makevectors (self.angles);
			QBUILTIN(qb::makevectors, E(G->self)->angles);
			// self.velocity = v_forward * 100 + '0 0 200';
			QSETV3(G->self, fld::velocity, 587390, (G->v_forward * 100.0f) + glm::vec3(0.0f, 0.0f, 200.0f));
		}
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 587393, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = ad_MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 587395, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setsize(self, self.ad_bbmins, self.ad_bbmaxs);
	QBUILTIN(qb::setsize, G->self, E(G->self)->ad_bbmins, E(G->self)->ad_bbmaxs);
	// self.view_ofs = '0 0 0';
	QSETV3(G->self, fld::view_ofs, 587401, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.view_ofs_z = self.maxs_z*0.5;
	QSETF(G->self, fld::view_ofs_z, 587405, E(G->self)->maxs.z * 0.5f);
	// self.touch = ad_SUB_Null;   // No more jump touching
	QSETI(G->self, fld::touch, 587407, G->ad_SUB_Null);
	// ad_FoundHuntTarget(ad_TRUE);   // Setup goals and warn other monsters
	qc::ad_FoundHuntTarget(G->TRUE_);
	// if (self.enemy.flags & ad_FL_CLIENT) ad_monster_sightsound();
	if ((float)((int)E(E(G->self)->enemy)->flags & (int)G->FL_CLIENT_) != 0.0f)
	{
		qc::ad_monster_sightsound();
	}
	// self.ad_th_stand = ad_voreling_idle1;
	QSETI(G->self, fld::ad_th_stand, 587417, G->ad_voreling_idle1);
	// self.ad_th_walk = ad_voreling_walk1;
	QSETI(G->self, fld::ad_th_walk, 587419, G->ad_voreling_walk1);
	// self.ad_th_run = ad_voreling_run1;
	QSETI(G->self, fld::ad_th_run, 587421, G->ad_voreling_run1);
	// self.ad_th_slide = ad_voreling_slide1;
	QSETI(G->self, fld::ad_th_slide, 587423, G->ad_voreling_slide1);
	// self.ad_th_melee = ad_voreling_bite1;
	QSETI(G->self, fld::ad_th_melee, 587425, G->ad_voreling_bite1);
	// if (self.spawnflags & ad_MON_VORELING_LARGE) self.ad_th_missile = ad_voreling_spit1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETI(G->self, fld::ad_th_missile, 587431, G->ad_voreling_spit1);
		// else self.ad_th_jump = ad_voreling_leap1;
	}
	else
	{
		QSETI(G->self, fld::ad_th_jump, 587434, G->ad_voreling_leap1);
		// if (!self.enemy) self.think = self.ad_th_stand;
	}
	if (!E(G->self)->enemy)
	{
		QSETI(G->self, fld::think, 587439, E(G->self)->ad_th_stand);
		// else self.think = self.ad_th_run;
	}
	else
	{
		QSETI(G->self, fld::think, 587443, E(G->self)->ad_th_run);
		// self.nextthink = time + 0.1;
	}
	QSETF(G->self, fld::nextthink, 587446, G->time + 0.100000001f);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:348
void ad_voreling_drop1 ()
{
	QCPP_ENTERF(17647, 2);
	// void() ad_voreling_drop1 =[ $drop1, ad_voreling_drop2 ] {};
	QCPP_STATE(19.0f, G->ad_voreling_drop2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:349
void ad_voreling_drop2 ()
{
	QCPP_ENTERF(17648, 2);
	// void() ad_voreling_drop2 =[ $drop2, ad_voreling_drop3 ] {};
	QCPP_STATE(20.0f, G->ad_voreling_drop3);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:350
void ad_voreling_drop3 ()
{
	QCPP_ENTERF(17649, 2);
	// void() ad_voreling_drop3 =[ $drop3, ad_voreling_drop4 ] {};
	QCPP_STATE(21.0f, G->ad_voreling_drop4);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:351
void ad_voreling_drop4 ()
{
	QCPP_ENTERF(17650, 2);
	// void() ad_voreling_drop4 =[ $drop4, ad_voreling_drop5 ] {};
	QCPP_STATE(22.0f, G->ad_voreling_drop5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:352
void ad_voreling_drop5 ()
{
	QCPP_ENTERF(17651, 4);
	// void() ad_voreling_drop5 =[ $drop5, ad_voreling_drop5 ] {
	QCPP_STATE(23.0f, G->ad_voreling_drop5);
	// if (self.ad_attack_timer < time || self.velocity_z == 0) ad_voreling_droptouch();
	if (E(G->self)->ad_attack_timer < G->time || E(G->self)->velocity.z == 0.0f)
	{
		qc::ad_voreling_droptouch();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:358
void ad_voreling_wakeup ()
{
	QCPP_ENTERF(17652, 3);
	float t0, t1;
	// if (self.health < 1) return;
	if (E(G->self)->health < 1.0f)
	{
		QCPP_LEAVE(); return;
	}
	// self.ad_th_walk = self.ad_th_run = self.ad_th_slide = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_slide, 587471, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_run, 587473, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_walk, 587475, G->ad_SUB_Null);
	// self.spawnflags = self.spawnflags - (self.spawnflags & ad_MON_VORELING_CEILING);
	t0 = E(G->self)->spawnflags - (float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	QSETF(G->self, fld::spawnflags, 587481, t0);
	// self.flags = ad_FL_MONSTER;   // reset flags
	QSETF(G->self, fld::flags, 587483, G->FL_MONSTER_);
	// if (ad_engine == ad_ENG_FITZ) self.origin_z = self.origin_z - 8;
	if (G->ad_engine == G->TRUE_)
	{
		QSETF(G->self, fld::origin_z, 587489, E(G->self)->origin.z - 8.0f);
		// else self.origin_z = self.origin_z - 32; // Unstick from ceiling
	}
	else
	{
		QSETF(G->self, fld::origin_z, 587494, E(G->self)->origin.z - 32.0f);
		// setorigin(self, self.origin);  // Move down slightly
	}
	QBUILTIN(qb::setorigin, G->self, E(G->self)->origin);
	// self.movetype = ad_MOVETYPE_TOSS;  // Affected by gravity
	QSETF(G->self, fld::movetype, 587499, G->QVR_HS_RIGHT_HIP_HOLSTER_);
	// self.solid = ad_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 587501, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_attack_timer = time + 1;  // Stuck timer
	QSETF(G->self, fld::ad_attack_timer, 587504, G->time + 1.0f);
	// self.ad_classmove = ad_MON_MOVEWALK;  // Back to walking/running
	QSETF(G->self, fld::ad_classmove, 587506, G->TRUE_);
	// self.ad_pain_finished = time + 1.5; // No pain
	QSETF(G->self, fld::ad_pain_finished, 587509, G->time + 1.5f);
	// ad_SUB_AttackFinished(2 + random()); // No attacking
	qc::ad_SUB_AttackFinished(2.0f + qbi::random());
	// makevectors (self.angles);   // Move towards face direction
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// self.velocity = v_forward * 50;  // Slight nudge forward
	QSETV3(G->self, fld::velocity, 587517, G->v_forward * 50.0f);
	// self.touch = ad_voreling_droptouch; // Touch something?
	QSETI(G->self, fld::touch, 587519, G->ad_voreling_droptouch);
	// if (!self.jump_flag)
	if (!QI(E(G->self)->jump_flag))
	{
		// self.jump_flag = time + 1 + random()*2; // Don't jump straight away
		t0 = G->time + 1.0f;
		t1 = qbi::random() * 2.0f;
		t0 = t0 + t1;
		QSETF(G->self, fld::jump_flag, 587527, t0);
	}
	// ad_voreling_drop1();      // Turn around, cat tricks!
	qc::ad_voreling_drop1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:394
void ad_voreling_growangle ()
{
	QCPP_ENTERF(17653, 6);
	float t0;
	// void() ad_voreling_growangle = {self.angles_y = self.angles_y + self.lefty;};
	t0 = E(G->self)->angles.y + E(G->self)->lefty;
	QSETF(G->self, fld::angles_y, 587534, t0);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:395
void ad_voreling_grow1 ()
{
	QCPP_ENTERF(17654, 2);
	// void() ad_voreling_grow1 = [ $grow1, ad_voreling_grow2 ] {};
	QCPP_STATE(24.0f, G->ad_voreling_grow2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:396
void ad_voreling_grow2 ()
{
	QCPP_ENTERF(17655, 2);
	// void() ad_voreling_grow2 = [ $grow2, ad_voreling_grow3 ] {ad_voreling_growangle();};
	QCPP_STATE(25.0f, G->ad_voreling_grow3);
	QCPP_CALL(587540, 0, qct::ad_voreling_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:397
void ad_voreling_grow3 ()
{
	QCPP_ENTERF(17656, 2);
	// void() ad_voreling_grow3 = [ $grow3, ad_voreling_grow4 ] {ad_voreling_growangle();};
	QCPP_STATE(26.0f, G->ad_voreling_grow4);
	QCPP_CALL(587543, 0, qct::ad_voreling_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:398
void ad_voreling_grow4 ()
{
	QCPP_ENTERF(17657, 2);
	// void() ad_voreling_grow4 = [ $grow4, ad_voreling_grow5 ] {ad_voreling_growangle();};
	QCPP_STATE(27.0f, G->ad_voreling_grow5);
	QCPP_CALL(587546, 0, qct::ad_voreling_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:399
void ad_voreling_grow5 ()
{
	QCPP_ENTERF(17658, 2);
	// void() ad_voreling_grow5 = [ $grow5, ad_voreling_grow6 ] {ad_voreling_growangle();};
	QCPP_STATE(28.0f, G->ad_voreling_grow6);
	QCPP_CALL(587549, 0, qct::ad_voreling_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:400
void ad_voreling_grow6 ()
{
	QCPP_ENTERF(17659, 2);
	// void() ad_voreling_grow6 = [ $grow6, ad_voreling_grow7 ] {ad_voreling_growangle();};
	QCPP_STATE(29.0f, G->ad_voreling_grow7);
	QCPP_CALL(587552, 0, qct::ad_voreling_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:401
void ad_voreling_grow7 ()
{
	QCPP_ENTERF(17660, 2);
	// void() ad_voreling_grow7 = [ $grow7, ad_voreling_grow8 ] {ad_voreling_growangle();};
	QCPP_STATE(30.0f, G->ad_voreling_grow8);
	QCPP_CALL(587555, 0, qct::ad_voreling_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:402
void ad_voreling_grow8 ()
{
	QCPP_ENTERF(17661, 2);
	// void() ad_voreling_grow8 = [ $grow8, ad_voreling_grow9 ] {ad_voreling_growangle();};
	QCPP_STATE(31.0f, G->ad_voreling_grow9);
	QCPP_CALL(587558, 0, qct::ad_voreling_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:403
void ad_voreling_grow9 ()
{
	QCPP_ENTERF(17662, 2);
	// void() ad_voreling_grow9 = [ $grow9, ad_voreling_grow10] {ad_voreling_growangle();};
	QCPP_STATE(32.0f, G->ad_voreling_grow10);
	QCPP_CALL(587561, 0, qct::ad_voreling_growangle);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:404
void ad_voreling_grow10 ()
{
	QCPP_ENTERF(17663, 3);
	float t0;
	// void() ad_voreling_grow10= [ $grow10, ad_voreling_run1 ] {
	QCPP_STATE(33.0f, G->ad_voreling_run1);
	// if (pointcontents(self.origin) == ad_CONTENT_SOLID) {
	QBUILTIN(qb::pointcontents, E(G->self)->origin);
	if (F(OFS_RETURN) == G->CONTENT_SOLID_)
	{
		// self.health = self.ad_gibhealth;
		QSETF(G->self, fld::health, 587569, E(G->self)->ad_gibhealth);
		// ad_Killed(self, self);
		qc::ad_Killed(G->self, G->self);
		// };
		QCPP_LEAVE(); return;
	}
	// self.angles_y = self.angles_y + self.lefty;
	t0 = E(G->self)->angles.y + E(G->self)->lefty;
	QSETF(G->self, fld::angles_y, 587578, t0);
	// ad_FoundHuntTarget(ad_TRUE);
	qc::ad_FoundHuntTarget(G->TRUE_);
	// self.ad_th_stand = ad_voreling_idle1;
	QSETI(G->self, fld::ad_th_stand, 587582, G->ad_voreling_idle1);
	// self.ad_th_walk = ad_voreling_walk1;
	QSETI(G->self, fld::ad_th_walk, 587584, G->ad_voreling_walk1);
	// self.ad_th_run = ad_voreling_run1;
	QSETI(G->self, fld::ad_th_run, 587586, G->ad_voreling_run1);
	// self.ad_th_slide = ad_voreling_slide1;
	QSETI(G->self, fld::ad_th_slide, 587588, G->ad_voreling_slide1);
	// self.ad_th_melee = ad_voreling_bite1;
	QSETI(G->self, fld::ad_th_melee, 587590, G->ad_voreling_bite1);
	// if (self.spawnflags & ad_MON_VORELING_LARGE) self.ad_th_missile = ad_voreling_spit1;
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		QSETI(G->self, fld::ad_th_missile, 587596, G->ad_voreling_spit1);
		// };
		QCPP_LEAVE(); return;
	}
	// self.ad_th_jump = ad_voreling_leap1;
	QSETI(G->self, fld::ad_th_jump, 587599, G->ad_voreling_leap1);
	// self.ad_th_jumpexit = ad_voreling_leap7;
	QSETI(G->self, fld::ad_th_jumpexit, 587601, G->ad_voreling_leap7);
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:433
void ad_voreling_grow ()
{
	QCPP_ENTERF(17664, 7);
	int t0;
	// self.ad_th_stand = self.ad_th_walk = self.ad_th_run  = ad_SUB_Null;
	QSETI(G->self, fld::ad_th_run, 587604, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_walk, 587606, G->ad_SUB_Null);
	QSETI(G->self, fld::ad_th_stand, 587608, G->ad_SUB_Null);
	// if (random() < 0.5) self.lefty = 36;
	t0 = QI(qbi::random() < 0.5f);
	if (t0)
	{
		QSETF(G->self, fld::lefty, 587613, 36.0f);
		// else self.lefty = -36;
	}
	else
	{
		QSETF(G->self, fld::lefty, 587616, -36.0f);
		// ad_monster_sightsound();
	}
	qc::ad_monster_sightsound();
	// ad_voreling_grow1();
	qc::ad_voreling_grow1();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:443
void ad_voreling_pain1 ()
{
	QCPP_ENTERF(17665, 2);
	// void() ad_voreling_pain1 =[ $pain1, ad_voreling_pain2 ] {};
	QCPP_STATE(56.0f, G->ad_voreling_pain2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:444
void ad_voreling_pain2 ()
{
	QCPP_ENTERF(17666, 2);
	// void() ad_voreling_pain2 =[ $pain2, ad_voreling_run1 ] {};
	QCPP_STATE(57.0f, G->ad_voreling_run1);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:448
void ad_voreling_pain (int, int ad_attacker, float ad_damage)
{
	QCPP_ENTERF(17667, 4);
	// if (self.spawnflags & ad_MON_VORELING_CEILING) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_pain_finished = time + 1;
		QSETF(G->self, fld::ad_pain_finished, 587630, G->time + 1.0f);
		// ad_voreling_wakeup();
		qc::ad_voreling_wakeup();
		// return;
		QCPP_LEAVE(); return;
	}
	// ad_monster_pain_check(ad_attacker, ad_damage);
	qc::ad_monster_pain_check(ad_attacker, ad_damage);
	// if (self.ad_pain_check > 0) {
	if (E(G->self)->ad_pain_check > 0.0f)
	{
		// sound (self, ad_CHAN_VOICE, self.ad_pain_sound, 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QI(QF(E(G->self)->ad_pain_sound)), 1.0f, G->TRUE_);
		// self.ad_pain_finished = time + 1;
		QSETF(G->self, fld::ad_pain_finished, 587647, G->time + 1.0f);
		// if (self.ad_pain_check == 1) ad_voreling_pain1();
		if (E(G->self)->ad_pain_check == 1.0f)
		{
			qc::ad_voreling_pain1();
			// };
			QCPP_LEAVE(); return;
		}
		// else if (self.ad_pain_check == 2) {
		if (E(G->self)->ad_pain_check == 2.0f)
		{
			// self.ad_pain_finished = time + 0.2;
			QSETF(G->self, fld::ad_pain_finished, 587658, G->time + 0.200000003f);
			// self.ad_axhitme = 0;
			QSETF(G->self, fld::ad_axhitme, 587660, 0.0f);
			// ad_voreling_pain1();
			qc::ad_voreling_pain1();
		}
		// };
	}
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:475
void ad_voreling_die1 ()
{
	QCPP_ENTERF(17668, 2);
	// void() ad_voreling_die1 =[ $death1, ad_voreling_die2 ] {};
	QCPP_STATE(58.0f, G->ad_voreling_die2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:476
void ad_voreling_die2 ()
{
	QCPP_ENTERF(17669, 2);
	// void() ad_voreling_die2 =[ $death2, ad_voreling_die3 ] {ad_monster_check_gib();};
	QCPP_STATE(59.0f, G->ad_voreling_die3);
	QCPP_CALL(587667, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:477
void ad_voreling_die3 ()
{
	QCPP_ENTERF(17670, 2);
	// void() ad_voreling_die3 =[ $death3, ad_voreling_die4 ] {ad_monster_check_gib();
	QCPP_STATE(60.0f, G->ad_voreling_die4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 587671, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:479
void ad_voreling_die4 ()
{
	QCPP_ENTERF(17671, 2);
	// void() ad_voreling_die4 =[ $death4, ad_voreling_die5 ] {};
	QCPP_STATE(61.0f, G->ad_voreling_die5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:480
void ad_voreling_die5 ()
{
	QCPP_ENTERF(17672, 2);
	// void() ad_voreling_die5 =[ $death5, ad_voreling_die6 ] {ad_monster_death_postcheck();};
	QCPP_STATE(62.0f, G->ad_voreling_die6);
	QCPP_CALL(587677, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:481
void ad_voreling_die6 ()
{
	QCPP_ENTERF(17673, 2);
	// void() ad_voreling_die6 =[ $death6, ad_voreling_die6 ] {ad_monster_deadbody_check();};
	QCPP_STATE(63.0f, G->ad_voreling_die6);
	QCPP_CALL(587680, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:484
void ad_voreling_dieB1 ()
{
	QCPP_ENTERF(17674, 2);
	// void() ad_voreling_dieB1 =[ $deathB1, ad_voreling_dieB2 ] {};
	QCPP_STATE(64.0f, G->ad_voreling_dieB2);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:485
void ad_voreling_dieB2 ()
{
	QCPP_ENTERF(17675, 2);
	// void() ad_voreling_dieB2 =[ $deathB2, ad_voreling_dieB3 ] {ad_monster_check_gib();};
	QCPP_STATE(65.0f, G->ad_voreling_dieB3);
	QCPP_CALL(587685, 0, qct::ad_monster_check_gib);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:486
void ad_voreling_dieB3 ()
{
	QCPP_ENTERF(17676, 2);
	// void() ad_voreling_dieB3 =[ $deathB3, ad_voreling_dieB4 ] {ad_monster_check_gib();
	QCPP_STATE(66.0f, G->ad_voreling_dieB4);
	qc::ad_monster_check_gib();
	// self.solid = ad_SOLID_NOT;};
	QSETF(G->self, fld::solid, 587689, 0.0f);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:488
void ad_voreling_dieB4 ()
{
	QCPP_ENTERF(17677, 2);
	// void() ad_voreling_dieB4 =[ $deathB4, ad_voreling_dieB5 ] {};
	QCPP_STATE(67.0f, G->ad_voreling_dieB5);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:489
void ad_voreling_dieB5 ()
{
	QCPP_ENTERF(17678, 2);
	// void() ad_voreling_dieB5 =[ $deathB5, ad_voreling_dieB6 ] {};
	QCPP_STATE(68.0f, G->ad_voreling_dieB6);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:490
void ad_voreling_dieB6 ()
{
	QCPP_ENTERF(17679, 2);
	// void() ad_voreling_dieB6 =[ $deathB6, ad_voreling_dieB7 ] {ad_monster_death_postcheck();};
	QCPP_STATE(69.0f, G->ad_voreling_dieB7);
	QCPP_CALL(587697, 0, qct::ad_monster_death_postcheck);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:491
void ad_voreling_dieB7 ()
{
	QCPP_ENTERF(17680, 2);
	// void() ad_voreling_dieB7 =[ $deathB7, ad_voreling_dieB7 ] {ad_monster_deadbody_check();};
	QCPP_STATE(70.0f, G->ad_voreling_dieB7);
	QCPP_CALL(587700, 0, qct::ad_monster_deadbody_check);
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:495
void ad_voreling_die ()
{
	QCPP_ENTERF(17681, 6);
	int t0;
	// self.max_health = ad_MON_NOGIBVELOCITY;
	QSETF(G->self, fld::max_health, 587702, G->MGH_HORDE_SQUAD_CAT_ERROR_);
	// if (self.spawnflags & ad_MON_VORELING_CEILING)
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_gibondeath = ad_TRUE;
		QSETF(G->self, fld::ad_gibondeath, 587708, G->TRUE_);
	}
	// ad_monster_death_precheck();
	qc::ad_monster_death_precheck();
	// if (!self.ad_gibbed) {
	if (!QI(E(G->self)->ad_gibbed))
	{
		// sound (self, ad_CHAN_VOICE, "voreling/death.wav", 1, ad_ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(69606, "voreling/death.wav"), 1.0f, G->TRUE_);
		// if (random() < 0.6) ad_voreling_die1();
		t0 = QI(qbi::random() < 0.600000024f);
		if (t0)
		{
			qc::ad_voreling_die1();
			// };
			QCPP_LEAVE(); return;
		}
		// else ad_voreling_dieB1();
		qc::ad_voreling_dieB1();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:519
void ad_monster_voreling ()
{
	QCPP_ENTERF(17682, 1);
	float t1 = F(86474); // (read before written on a path: the VM's slot)
	float t0;
	// if (ad_monster_checkspawn() == ad_TRUE) return;
	F(OFS_RETURN) = qc::ad_monster_checkspawn();
	if (F(OFS_RETURN) == G->TRUE_)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.spawnflags & ad_MON_VORELING_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// self.mdl = "progs/mon_vorelingp.mdl";
		QSETI(G->self, fld::mdl, 587734, QSTR(69607, "progs/mon_vorelingp.mdl"));
		// self.ad_gib1mdl = "progs/gib_vorelegp.mdl"; // Single Leg
		QSETI(G->self, fld::ad_gib1mdl, 587736, QSTR(69608, "progs/gib_vorelegp.mdl"));
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
		// precache_model (self.ad_gib1mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
		// precache_model (ad_MODEL_PROJ_VORE);   // Spit Projectile
		QBUILTIN(qb::precache_model, G->ad_MODEL_PROJ_VORE);
	}
	// if (!(self.spawnflags & ad_MON_VORELING_LARGE) ||
	t0 = !(float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_);
	if (!QI(t0))
	{
		// self.ad_classtype == ad_CT_CACHEVORELING) {
		t1 = E(G->self)->ad_classtype == G->ad_CT_CACHEVORELING;
	}
	if (t0 || t1)
	{
		// self.mdl = "progs/mon_voreling.mdl";
		QSETI(G->self, fld::mdl, 587752, QSTR(69609, "progs/mon_voreling.mdl"));
		// self.ad_gib1mdl = "progs/gib_voreleg.mdl";  // Single Leg
		QSETI(G->self, fld::ad_gib1mdl, 587754, QSTR(69610, "progs/gib_voreleg.mdl"));
		// precache_model (self.mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->mdl));
		// precache_model (self.ad_gib1mdl);
		QBUILTIN(qb::precache_model, QF(E(G->self)->ad_gib1mdl));
	}
	// self.ad_idle_sound = "voreling/idle.wav";
	QSETI(G->self, fld::ad_idle_sound, 587760, QSTR(69611, "voreling/idle.wav"));
	// precache_sound (self.ad_idle_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_idle_sound));
	// precache_sound("voreling/death.wav");
	QBUILTIN(qb::precache_sound, QSTR(69606, "voreling/death.wav"));
	// self.ad_pain_sound = "voreling/pain.wav";
	QSETI(G->self, fld::ad_pain_sound, 587766, QSTR(69612, "voreling/pain.wav"));
	// precache_sound(self.ad_pain_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_pain_sound));
	// precache_sound("voreling/miss.wav"); // Spit misses
	QBUILTIN(qb::precache_sound, QSTR(67640, "voreling/miss.wav"));
	// precache_sound("voreling/hiss2.wav"); // Spit attack
	QBUILTIN(qb::precache_sound, QSTR(69603, "voreling/hiss2.wav"));
	// precache_sound("voreling/attackmunch.wav");
	QBUILTIN(qb::precache_sound, QSTR(69604, "voreling/attackmunch.wav"));
	// precache_sound("voreling/attacktear.wav");
	QBUILTIN(qb::precache_sound, QSTR(69605, "voreling/attacktear.wav"));
	// precache_sound("voreling/jumpland.wav");
	QBUILTIN(qb::precache_sound, QSTR(69613, "voreling/jumpland.wav"));
	// self.ad_sight_sound = "voreling/sight.wav";
	QSETI(G->self, fld::ad_sight_sound, 587780, QSTR(69614, "voreling/sight.wav"));
	// precache_sound (self.ad_sight_sound);
	QBUILTIN(qb::precache_sound, QF(E(G->self)->ad_sight_sound));
	// if (self.ad_classtype != ad_CT_CACHEVORELING) ad_setup_voreling();
	if (E(G->self)->ad_classtype != G->ad_CT_CACHEVORELING)
	{
		qc::ad_setup_voreling();
	}
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:563
void ad_monster_shalrathminion ()
{
	QCPP_ENTERF(17683, 5);
	// self.ad_classtype = ad_CT_CACHEVORELING;
	QSETF(G->self, fld::ad_classtype, 587789, G->ad_CT_CACHEVORELING);
	// self.spawnflags = ad_MON_VORELING_LARGE; // Precache both vorelings
	QSETF(G->self, fld::spawnflags, 587791, G->VR_ATT_DAGGER_);
	// ad_monster_voreling();
	qc::ad_monster_voreling();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:571
void ad_setup_voreling ()
{
	QCPP_ENTERF(17684, 7);
	int t0;
	// self.solid = ad_SOLID_NOT;    // No interaction with world
	QSETF(G->self, fld::solid, 587795, 0.0f);
	// self.movetype = ad_MOVETYPE_NONE;  // Static item, no movement
	QSETF(G->self, fld::movetype, 587797, 0.0f);
	// if (self.ad_bboxtype < 1) self.ad_bboxtype = ad_BBOX_TINY;
	if (E(G->self)->ad_bboxtype < 1.0f)
	{
		QSETF(G->self, fld::ad_bboxtype, 587802, G->TRUE_);
	}
	// self.ad_gibbed = ad_FALSE;
	QSETF(G->self, fld::ad_gibbed, 587804, 0.0f);
	// self.ad_pain_flinch = 10;    // Always flinch
	QSETF(G->self, fld::ad_pain_flinch, 587806, 10.0f);
	// self.ad_steptype = ad_FS_TYPELIGHT;
	QSETF(G->self, fld::ad_steptype, 587808, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.ad_pain_longanim = ad_TRUE;   // can be chopped with shadow axe
	QSETF(G->self, fld::ad_pain_longanim, 587810, G->TRUE_);
	// self.ad_blockudeath = ad_TRUE;   // No humanoid death sound
	QSETF(G->self, fld::ad_blockudeath, 587812, G->TRUE_);
	// self.ad_meleeoffset = '20 0 0';  // Bite attack offset
	QSETV3(G->self, fld::ad_meleeoffset, 587814, glm::vec3(20.0f, 0.0f, 0.0f));
	// self.ad_attack_offset = '14 0 8';  // Used by purple voreling, at jaws
	QSETV3(G->self, fld::ad_attack_offset, 587816, glm::vec3(14.0f, 0.0f, 8.0f));
	// self.ad_movespeed = 1;     // Can never be a turret
	QSETF(G->self, fld::ad_movespeed, 587818, 1.0f);
	// self.ad_poisonous = ad_FALSE;    // Use swamplings if wanting poison
	QSETF(G->self, fld::ad_poisonous, 587820, 0.0f);
	// self.ad_deathstring = " was nibbled by a Voreling\n";
	QSETI(G->self, fld::ad_deathstring, 587822, QSTR(69615, " was nibbled by a Voreling\n"));
	// self.ad_resist_shells = self.ad_resist_nails = 0;
	QSETF(G->self, fld::ad_resist_nails, 587824, 0.0f);
	QSETF(G->self, fld::ad_resist_shells, 587826, 0.0f);
	// self.ad_resist_rockets = self.ad_resist_cells = 0;
	QSETF(G->self, fld::ad_resist_cells, 587828, 0.0f);
	QSETF(G->self, fld::ad_resist_rockets, 587830, 0.0f);
	// self.ad_th_checkattack = ad_VorelingCheckAttack;
	QSETI(G->self, fld::ad_th_checkattack, 587832, G->ad_VorelingCheckAttack);
	// self.ad_th_pain = ad_voreling_pain;
	QSETI(G->self, fld::ad_th_pain, 587834, G->ad_voreling_pain);
	// self.ad_th_die = ad_voreling_die;
	QSETI(G->self, fld::ad_th_die, 587836, G->ad_voreling_die);
	// if(!self.ad_classtype) self.ad_classtype = ad_CT_MONVORELING;
	if (!QI(E(G->self)->ad_classtype))
	{
		QSETF(G->self, fld::ad_classtype, 587840, G->ad_CT_MONVORELING);
	}
	// self.ad_classgroup = ad_CG_SPIDER;
	QSETF(G->self, fld::ad_classgroup, 587842, G->ad_CG_SPIDER);
	// self.ad_classmove = ad_MON_MOVEWALK;
	QSETF(G->self, fld::ad_classmove, 587844, G->TRUE_);
	// if (self.spawnflags & ad_MON_VORELING_LARGE) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// if (self.health < 1) self.health = 60;
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 587853, 60.0f);
		}
		// self.ad_gibhealth = -25;
		QSETF(G->self, fld::ad_gibhealth, 587855, -25.0f);
		// self.ad_th_missile = ad_voreling_spit1;
		QSETI(G->self, fld::ad_th_missile, 587857, G->ad_voreling_spit1);
		// else {
		// if (self.health < 1) self.health = 30;
	}
	else
	{
		if (E(G->self)->health < 1.0f)
		{
			QSETF(G->self, fld::health, 587863, 30.0f);
		}
		// self.ad_gibhealth = -20;
		QSETF(G->self, fld::ad_gibhealth, 587865, -20.0f);
		// self.ad_th_jump = ad_voreling_leap1;
		QSETI(G->self, fld::ad_th_jump, 587867, G->ad_voreling_leap1);
		// self.ad_th_jumpexit = ad_voreling_leap7;
		QSETI(G->self, fld::ad_th_jumpexit, 587869, G->ad_voreling_leap7);
		// if (ad_CheckZeroVector(self.ad_jumpdist)) self.ad_jumpdist = '500 0 200';
		t0 = QI(qc::ad_CheckZeroVector(E(G->self)->ad_jumpdist) != 0.0f);
		if (t0)
		{
			QSETV3(G->self, fld::ad_jumpdist, 587875, glm::vec3(500.0f, 0.0f, 200.0f));
		}
		// if (self.ad_jumprange_x <= 0) self.ad_jumprange_x = ad_MONAI_JUMPVORELINGNEAR;
		if (E(G->self)->ad_jumprange.x <= 0.0f)
		{
			QSETF(G->self, fld::ad_jumprange_x, 587880, G->VR_TD_FROM_);
		}
		// if (self.ad_jumprange_y <= self.ad_jumprange_x) self.ad_jumprange_y = ad_MONAI_JUMPVORELINGFAR;
		if (E(G->self)->ad_jumprange.y <= E(G->self)->ad_jumprange.x)
		{
			QSETF(G->self, fld::ad_jumprange_y, 587886, G->MAX_CHARMER_DISTANCE_);
		}
		// if (self.ad_dangle) {
	}
	if (E(G->self)->ad_dangle != 0.0f)
	{
		// self.spawnflags = self.spawnflags | ad_MON_VORELING_CEILING;
		QSETF(G->self, fld::spawnflags, 587893, (float)((int)E(G->self)->spawnflags | (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_));
	}
	// if (self.spawnflags & ad_MON_VORELING_CEILING) {
	if ((float)((int)E(G->self)->spawnflags & (int)G->QVR_HS_RIGHT_SHOULDER_HOLSTER_) != 0.0f)
	{
		// self.ad_th_stand = self.ad_th_walk = ad_voreling_idleup1;
		QSETI(G->self, fld::ad_th_walk, 587899, G->ad_voreling_idleup1);
		QSETI(G->self, fld::ad_th_stand, 587901, G->ad_voreling_idleup1);
		// self.ad_th_run = self.ad_th_slide = ad_voreling_wakeup;
		QSETI(G->self, fld::ad_th_slide, 587903, G->ad_voreling_wakeup);
		QSETI(G->self, fld::ad_th_run, 587905, G->ad_voreling_wakeup);
		// self.ad_th_melee = self.ad_th_missile = self.ad_th_jump = ad_voreling_wakeup;
		QSETI(G->self, fld::ad_th_jump, 587907, G->ad_voreling_wakeup);
		QSETI(G->self, fld::ad_th_missile, 587909, G->ad_voreling_wakeup);
		QSETI(G->self, fld::ad_th_melee, 587911, G->ad_voreling_wakeup);
		// else if (self.ad_classtype == ad_CT_MINIONVORELING) {
	}
	else if (E(G->self)->ad_classtype == G->ad_CT_MINIONVORELING)
	{
		// self.ad_th_stand = self.ad_th_walk = self.ad_th_run = ad_voreling_grow;
		QSETI(G->self, fld::ad_th_run, 587917, G->ad_voreling_grow);
		QSETI(G->self, fld::ad_th_walk, 587919, G->ad_voreling_grow);
		QSETI(G->self, fld::ad_th_stand, 587921, G->ad_voreling_grow);
		// self.ad_th_melee = self.ad_th_slide = ad_SUB_Null;
		QSETI(G->self, fld::ad_th_slide, 587923, G->ad_SUB_Null);
		QSETI(G->self, fld::ad_th_melee, 587925, G->ad_SUB_Null);
		// self.ad_th_missile = self.ad_th_jump = ad_SUB_Null;
		QSETI(G->self, fld::ad_th_jump, 587927, G->ad_SUB_Null);
		QSETI(G->self, fld::ad_th_missile, 587929, G->ad_SUB_Null);
		// else {
		// self.ad_th_stand = ad_voreling_idle1;
	}
	else
	{
		QSETI(G->self, fld::ad_th_stand, 587932, G->ad_voreling_idle1);
		// self.ad_th_walk = ad_voreling_walk1;
		QSETI(G->self, fld::ad_th_walk, 587934, G->ad_voreling_walk1);
		// self.ad_th_run = ad_voreling_run1;
		QSETI(G->self, fld::ad_th_run, 587936, G->ad_voreling_run1);
		// self.ad_th_melee = ad_voreling_bite1;
		QSETI(G->self, fld::ad_th_melee, 587938, G->ad_voreling_bite1);
		// self.ad_th_slide = ad_voreling_slide1;
		QSETI(G->self, fld::ad_th_slide, 587940, G->ad_voreling_slide1);
		// ad_monster_start();
	}
	qc::ad_monster_start();
	// };
	QCPP_LEAVE(); return;
}

// ad/ad_mon_voreling.qc:655
void ad_minion_voreling (glm::vec3 ad_minion_org, int ad_minion_targ)
{
	QCPP_ENTERF(17685, 2);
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
	// ad_minion.classname = "monster_voreling"; // For function searching
	QSETI(ad_minion, fld::classname, 587954, QSTR(57081, "monster_voreling"));
	// setorigin(ad_minion, ad_minion_org);   // Move to new location
	QBUILTIN(qb::setorigin, ad_minion, ad_minion_org);
	// ad_minion.owner = self.owner;    // Spawner Parent Link
	QSETI(ad_minion, fld::owner, 587960, E(G->self)->owner);
	// self.owner = ad_minion;     // Stop gibs interacting with minion
	QSETI(G->self, fld::owner, 587962, ad_minion);
	// ad_minion.effects = ad_minion.flags = 0;  // make sure are blank
	QSETF(ad_minion, fld::flags, 587964, 0.0f);
	QSETF(ad_minion, fld::effects, 587966, 0.0f);
	// ad_minion.ad_gibondeath = 1;     // Always gib on death
	QSETF(ad_minion, fld::ad_gibondeath, 587968, 1.0f);
	// ad_minion.ad_classtype = ad_CT_MINIONVORELING; // Special minion class
	QSETF(ad_minion, fld::ad_classtype, 587970, G->ad_CT_MINIONVORELING);
	// ad_minion.enemy = ad_minion_targ;    // Target to attack
	QSETI(ad_minion, fld::enemy, 587972, ad_minion_targ);
	// ad_minion.spawnflags = 0;
	QSETF(ad_minion, fld::spawnflags, 587974, 0.0f);
	// ad_minion.ad_minion_active = ad_TRUE;   // Minion flag
	QSETF(ad_minion, fld::ad_minion_active, 587976, G->TRUE_);
	// ad_minion.ad_bodyfadeaway = ad_TRUE;    // Get rid of body
	QSETF(ad_minion, fld::ad_bodyfadeaway, 587978, G->TRUE_);
	// if (random() < 0.2) ad_minion.spawnflags = ad_MON_VORELING_LARGE;
	t0 = qbi::random() < 0.200000003f;
	if (QI(t0))
	{
		QSETF(ad_minion, fld::spawnflags, 587983, G->VR_ATT_DAGGER_);
		// else ad_minion.spawnflags = 0;
	}
	else
	{
		QSETF(ad_minion, fld::spawnflags, 587986, 0.0f);
		// if (ad_minion.spawnflags & ad_MON_VORELING_LARGE) {
	}
	if ((float)((int)E(ad_minion)->spawnflags & (int)G->VR_ATT_DAGGER_) != 0.0f)
	{
		// ad_minion.mdl = "progs/mon_vorelingp.mdl";  // Purpler horror
		QSETI(ad_minion, fld::mdl, 587992, QSTR(69607, "progs/mon_vorelingp.mdl"));
		// ad_minion.ad_gib1mdl = "progs/gib_vorelegp.mdl"; // Single Leg
		QSETI(ad_minion, fld::ad_gib1mdl, 587994, QSTR(69608, "progs/gib_vorelegp.mdl"));
		// else {
		// ad_minion.mdl = "progs/mon_voreling.mdl";  // Creamy delight
	}
	else
	{
		QSETI(ad_minion, fld::mdl, 587997, QSTR(69609, "progs/mon_voreling.mdl"));
		// ad_minion.ad_gib1mdl = "progs/gib_voreleg.mdl"; // Single Leg
		QSETI(ad_minion, fld::ad_gib1mdl, 587999, QSTR(69610, "progs/gib_voreleg.mdl"));
		// ad_minion.ad_idle_sound = "voreling/idle.wav";
	}
	QSETI(ad_minion, fld::ad_idle_sound, 588001, QSTR(69611, "voreling/idle.wav"));
	// ad_minion.ad_sight_sound = "voreling/sight.wav";
	QSETI(ad_minion, fld::ad_sight_sound, 588003, QSTR(69614, "voreling/sight.wav"));
	// ad_minion.ad_pain_sound = "voreling/pain.wav";
	QSETI(ad_minion, fld::ad_pain_sound, 588005, QSTR(69612, "voreling/pain.wav"));
	// ad_minion.nextthink = time + 0.01;
	QSETF(ad_minion, fld::nextthink, 588008, G->time + 0.00999999978f);
	// ad_minion.think = ad_setup_voreling;
	QSETI(ad_minion, fld::think, 588010, G->ad_setup_voreling);
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void ad_voreling_idle1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle1 ();
	QCPP_DONEG();
}
void ad_voreling_idle2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle2 ();
	QCPP_DONEG();
}
void ad_voreling_idle3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle3 ();
	QCPP_DONEG();
}
void ad_voreling_idle4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle4 ();
	QCPP_DONEG();
}
void ad_voreling_idle5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle5 ();
	QCPP_DONEG();
}
void ad_voreling_idle6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle6 ();
	QCPP_DONEG();
}
void ad_voreling_idle7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle7 ();
	QCPP_DONEG();
}
void ad_voreling_idle8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle8 ();
	QCPP_DONEG();
}
void ad_voreling_idle9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle9 ();
	QCPP_DONEG();
}
void ad_voreling_idle10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle10 ();
	QCPP_DONEG();
}
void ad_voreling_idle11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle11 ();
	QCPP_DONEG();
}
void ad_voreling_idle12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle12 ();
	QCPP_DONEG();
}
void ad_voreling_idle13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idle13 ();
	QCPP_DONEG();
}
void ad_voreling_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_walk1 ();
	QCPP_DONEG();
}
void ad_voreling_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_walk2 ();
	QCPP_DONEG();
}
void ad_voreling_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_walk3 ();
	QCPP_DONEG();
}
void ad_voreling_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_walk4 ();
	QCPP_DONEG();
}
void ad_voreling_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_walk5 ();
	QCPP_DONEG();
}
void ad_voreling_runpause ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runpause ();
	QCPP_DONEG();
}
void ad_voreling_runp1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp1 ();
	QCPP_DONEG();
}
void ad_voreling_runp2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp2 ();
	QCPP_DONEG();
}
void ad_voreling_runp3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp3 ();
	QCPP_DONEG();
}
void ad_voreling_runp4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp4 ();
	QCPP_DONEG();
}
void ad_voreling_runp5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp5 ();
	QCPP_DONEG();
}
void ad_voreling_runp6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp6 ();
	QCPP_DONEG();
}
void ad_voreling_runp7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp7 ();
	QCPP_DONEG();
}
void ad_voreling_runp8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp8 ();
	QCPP_DONEG();
}
void ad_voreling_runp9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp9 ();
	QCPP_DONEG();
}
void ad_voreling_runp10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp10 ();
	QCPP_DONEG();
}
void ad_voreling_runp11 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp11 ();
	QCPP_DONEG();
}
void ad_voreling_runp12 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp12 ();
	QCPP_DONEG();
}
void ad_voreling_runp13 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_runp13 ();
	QCPP_DONEG();
}
void ad_voreling_checkpause ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_checkpause (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_voreling_run1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run1 ();
	QCPP_DONEG();
}
void ad_voreling_run2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run2 ();
	QCPP_DONEG();
}
void ad_voreling_run3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run3 ();
	QCPP_DONEG();
}
void ad_voreling_run4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run4 ();
	QCPP_DONEG();
}
void ad_voreling_run5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run5 ();
	QCPP_DONEG();
}
void ad_voreling_run6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run6 ();
	QCPP_DONEG();
}
void ad_voreling_run7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run7 ();
	QCPP_DONEG();
}
void ad_voreling_run8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_run8 ();
	QCPP_DONEG();
}
void ad_voreling_slide1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_slide1 ();
	QCPP_DONEG();
}
void ad_voreling_slide2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_slide2 ();
	QCPP_DONEG();
}
void ad_voreling_slide3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_slide3 ();
	QCPP_DONEG();
}
void ad_voreling_slide4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_slide4 ();
	QCPP_DONEG();
}
void ad_voreling_slide5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_slide5 ();
	QCPP_DONEG();
}
void ad_voreling_spitacid ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spitacid (F(OFS_PARM0));
	QCPP_DONEG();
}
void ad_voreling_spit1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit1 ();
	QCPP_DONEG();
}
void ad_voreling_spit2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit2 ();
	QCPP_DONEG();
}
void ad_voreling_spit3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit3 ();
	QCPP_DONEG();
}
void ad_voreling_spit4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit4 ();
	QCPP_DONEG();
}
void ad_voreling_spit5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit5 ();
	QCPP_DONEG();
}
void ad_voreling_spit6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit6 ();
	QCPP_DONEG();
}
void ad_voreling_spit7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit7 ();
	QCPP_DONEG();
}
void ad_voreling_spit8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit8 ();
	QCPP_DONEG();
}
void ad_voreling_spit9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_spit9 ();
	QCPP_DONEG();
}
void ad_voreling_melee ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_melee ();
	QCPP_DONEG();
}
void ad_voreling_bite1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite1 ();
	QCPP_DONEG();
}
void ad_voreling_bite2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite2 ();
	QCPP_DONEG();
}
void ad_voreling_bite3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite3 ();
	QCPP_DONEG();
}
void ad_voreling_bite4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite4 ();
	QCPP_DONEG();
}
void ad_voreling_bite5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite5 ();
	QCPP_DONEG();
}
void ad_voreling_bite6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite6 ();
	QCPP_DONEG();
}
void ad_voreling_bite7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_bite7 ();
	QCPP_DONEG();
}
void ad_Voreling_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_Voreling_JumpTouch ();
	QCPP_DONEG();
}
void ad_voreling_leap1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap1 ();
	QCPP_DONEG();
}
void ad_voreling_leap2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap2 ();
	QCPP_DONEG();
}
void ad_voreling_leap3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap3 ();
	QCPP_DONEG();
}
void ad_voreling_leap4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap4 ();
	QCPP_DONEG();
}
void ad_voreling_leap5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap5 ();
	QCPP_DONEG();
}
void ad_voreling_leap6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap6 ();
	QCPP_DONEG();
}
void ad_voreling_leap7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap7 ();
	QCPP_DONEG();
}
void ad_voreling_leap8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap8 ();
	QCPP_DONEG();
}
void ad_voreling_leap9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_leap9 ();
	QCPP_DONEG();
}
void ad_voreling_idleup1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup1 ();
	QCPP_DONEG();
}
void ad_voreling_idleup2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup2 ();
	QCPP_DONEG();
}
void ad_voreling_idleup3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup3 ();
	QCPP_DONEG();
}
void ad_voreling_idleup4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup4 ();
	QCPP_DONEG();
}
void ad_voreling_idleup5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup5 ();
	QCPP_DONEG();
}
void ad_voreling_idleup6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_idleup6 ();
	QCPP_DONEG();
}
void ad_voreling_droptouch ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_droptouch ();
	QCPP_DONEG();
}
void ad_voreling_drop1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_drop1 ();
	QCPP_DONEG();
}
void ad_voreling_drop2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_drop2 ();
	QCPP_DONEG();
}
void ad_voreling_drop3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_drop3 ();
	QCPP_DONEG();
}
void ad_voreling_drop4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_drop4 ();
	QCPP_DONEG();
}
void ad_voreling_drop5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_drop5 ();
	QCPP_DONEG();
}
void ad_voreling_wakeup ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_wakeup ();
	QCPP_DONEG();
}
void ad_voreling_growangle ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_growangle ();
	QCPP_DONEG();
}
void ad_voreling_grow1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow1 ();
	QCPP_DONEG();
}
void ad_voreling_grow2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow2 ();
	QCPP_DONEG();
}
void ad_voreling_grow3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow3 ();
	QCPP_DONEG();
}
void ad_voreling_grow4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow4 ();
	QCPP_DONEG();
}
void ad_voreling_grow5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow5 ();
	QCPP_DONEG();
}
void ad_voreling_grow6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow6 ();
	QCPP_DONEG();
}
void ad_voreling_grow7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow7 ();
	QCPP_DONEG();
}
void ad_voreling_grow8 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow8 ();
	QCPP_DONEG();
}
void ad_voreling_grow9 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow9 ();
	QCPP_DONEG();
}
void ad_voreling_grow10 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow10 ();
	QCPP_DONEG();
}
void ad_voreling_grow ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_grow ();
	QCPP_DONEG();
}
void ad_voreling_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_pain1 ();
	QCPP_DONEG();
}
void ad_voreling_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_pain2 ();
	QCPP_DONEG();
}
void ad_voreling_pain ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_pain (I(OFS_PARM0), I(OFS_PARM1), F(OFS_PARM2));
	QCPP_DONEG();
}
void ad_voreling_die1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die1 ();
	QCPP_DONEG();
}
void ad_voreling_die2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die2 ();
	QCPP_DONEG();
}
void ad_voreling_die3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die3 ();
	QCPP_DONEG();
}
void ad_voreling_die4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die4 ();
	QCPP_DONEG();
}
void ad_voreling_die5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die5 ();
	QCPP_DONEG();
}
void ad_voreling_die6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die6 ();
	QCPP_DONEG();
}
void ad_voreling_dieB1 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB1 ();
	QCPP_DONEG();
}
void ad_voreling_dieB2 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB2 ();
	QCPP_DONEG();
}
void ad_voreling_dieB3 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB3 ();
	QCPP_DONEG();
}
void ad_voreling_dieB4 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB4 ();
	QCPP_DONEG();
}
void ad_voreling_dieB5 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB5 ();
	QCPP_DONEG();
}
void ad_voreling_dieB6 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB6 ();
	QCPP_DONEG();
}
void ad_voreling_dieB7 ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_dieB7 ();
	QCPP_DONEG();
}
void ad_voreling_die ()
{
	float *const qg = qcvm->globals;
	qc::ad_voreling_die ();
	QCPP_DONEG();
}
void ad_monster_voreling ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_voreling ();
	QCPP_DONEG();
}
void ad_monster_shalrathminion ()
{
	float *const qg = qcvm->globals;
	qc::ad_monster_shalrathminion ();
	QCPP_DONEG();
}
void ad_setup_voreling ()
{
	float *const qg = qcvm->globals;
	qc::ad_setup_voreling ();
	QCPP_DONEG();
}
void ad_minion_voreling ()
{
	float *const qg = qcvm->globals;
	qc::ad_minion_voreling (QV(OFS_PARM0), I(OFS_PARM1));
	QCPP_DONEG();
}
} // namespace qct
