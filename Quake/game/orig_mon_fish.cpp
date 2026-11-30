// orig_mon_fish.cpp -- the game code of QuakeC's orig_mon_fish.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon_fish.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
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
constexpr int solid = 9;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int cnt = 519;
constexpr int health = 48;
constexpr int th_stand = 462;
constexpr int th_walk = 463;
constexpr int th_run = 464;
constexpr int th_die = 468;
constexpr int th_pain = 467;
constexpr int th_melee = 466;
constexpr int use = 43;
constexpr int movetype = 8;
} // namespace fld
namespace qb
{
constexpr int remove = 14;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
constexpr int setmodel = 4;
constexpr int setsize = 5;
} // namespace qb
} // namespace

namespace qc
{

// orig_mon_fish.qc:21
void f_stand1 ()
{
	QCPP_ENTERF(5229, 2);
	// void() f_stand1  =[      $swim1, f_stand2 ] {ai_stand();};
	QCPP_STATE(39.0f, G->f_stand2);
	QCPP_CALL(356716, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:22
void f_stand2 ()
{
	QCPP_ENTERF(5230, 2);
	// void() f_stand2  =[      $swim2, f_stand3 ] {ai_stand();};
	QCPP_STATE(40.0f, G->f_stand3);
	QCPP_CALL(356719, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:23
void f_stand3 ()
{
	QCPP_ENTERF(5231, 2);
	// void() f_stand3  =[      $swim3, f_stand4 ] {ai_stand();};
	QCPP_STATE(41.0f, G->f_stand4);
	QCPP_CALL(356722, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:24
void f_stand4 ()
{
	QCPP_ENTERF(5232, 2);
	// void() f_stand4  =[      $swim4, f_stand5 ] {ai_stand();};
	QCPP_STATE(42.0f, G->f_stand5);
	QCPP_CALL(356725, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:25
void f_stand5 ()
{
	QCPP_ENTERF(5233, 2);
	// void() f_stand5  =[      $swim5, f_stand6 ] {ai_stand();};
	QCPP_STATE(43.0f, G->f_stand6);
	QCPP_CALL(356728, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:26
void f_stand6 ()
{
	QCPP_ENTERF(5234, 2);
	// void() f_stand6  =[      $swim6, f_stand7 ] {ai_stand();};
	QCPP_STATE(44.0f, G->f_stand7);
	QCPP_CALL(356731, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:27
void f_stand7 ()
{
	QCPP_ENTERF(5235, 2);
	// void() f_stand7  =[      $swim7, f_stand8 ] {ai_stand();};
	QCPP_STATE(45.0f, G->f_stand8);
	QCPP_CALL(356734, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:28
void f_stand8 ()
{
	QCPP_ENTERF(5236, 2);
	// void() f_stand8  =[      $swim8, f_stand9 ] {ai_stand();};
	QCPP_STATE(46.0f, G->f_stand9);
	QCPP_CALL(356737, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:29
void f_stand9 ()
{
	QCPP_ENTERF(5237, 2);
	// void() f_stand9  =[      $swim9, f_stand10  ] {ai_stand();};
	QCPP_STATE(47.0f, G->f_stand10);
	QCPP_CALL(356740, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:30
void f_stand10 ()
{
	QCPP_ENTERF(5238, 2);
	// void() f_stand10 =[      $swim10, f_stand11 ] {ai_stand();};
	QCPP_STATE(48.0f, G->f_stand11);
	QCPP_CALL(356743, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:31
void f_stand11 ()
{
	QCPP_ENTERF(5239, 2);
	// void() f_stand11 =[      $swim11, f_stand12 ] {ai_stand();};
	QCPP_STATE(49.0f, G->f_stand12);
	QCPP_CALL(356746, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:32
void f_stand12 ()
{
	QCPP_ENTERF(5240, 2);
	// void() f_stand12 =[      $swim12, f_stand13 ] {ai_stand();};
	QCPP_STATE(50.0f, G->f_stand13);
	QCPP_CALL(356749, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:33
void f_stand13 ()
{
	QCPP_ENTERF(5241, 2);
	// void() f_stand13 =[      $swim13, f_stand14 ] {ai_stand();};
	QCPP_STATE(51.0f, G->f_stand14);
	QCPP_CALL(356752, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:34
void f_stand14 ()
{
	QCPP_ENTERF(5242, 2);
	// void() f_stand14 =[      $swim14, f_stand15 ] {ai_stand();};
	QCPP_STATE(52.0f, G->f_stand15);
	QCPP_CALL(356755, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:35
void f_stand15 ()
{
	QCPP_ENTERF(5243, 2);
	// void() f_stand15 =[      $swim15, f_stand16 ] {ai_stand();};
	QCPP_STATE(53.0f, G->f_stand16);
	QCPP_CALL(356758, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:36
void f_stand16 ()
{
	QCPP_ENTERF(5244, 2);
	// void() f_stand16 =[      $swim16, f_stand17 ] {ai_stand();};
	QCPP_STATE(54.0f, G->f_stand17);
	QCPP_CALL(356761, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:37
void f_stand17 ()
{
	QCPP_ENTERF(5245, 2);
	// void() f_stand17 =[      $swim17, f_stand18 ] {ai_stand();};
	QCPP_STATE(55.0f, G->f_stand18);
	QCPP_CALL(356764, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:38
void f_stand18 ()
{
	QCPP_ENTERF(5246, 2);
	// void() f_stand18 =[      $swim18, f_stand1 ] {ai_stand();};
	QCPP_STATE(56.0f, G->f_stand1);
	QCPP_CALL(356767, 0, qct::ai_stand);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:40
void f_walk1 ()
{
	QCPP_ENTERF(5247, 3);
	// void() f_walk1  =[      $swim1, f_walk2 ] {ai_walk(8);};
	QCPP_STATE(39.0f, G->f_walk2);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356771, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:41
void f_walk2 ()
{
	QCPP_ENTERF(5248, 3);
	// void() f_walk2  =[      $swim2, f_walk3 ] {ai_walk(8);};
	QCPP_STATE(40.0f, G->f_walk3);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356775, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:42
void f_walk3 ()
{
	QCPP_ENTERF(5249, 3);
	// void() f_walk3  =[      $swim3, f_walk4 ] {ai_walk(8);};
	QCPP_STATE(41.0f, G->f_walk4);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356779, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:43
void f_walk4 ()
{
	QCPP_ENTERF(5250, 3);
	// void() f_walk4  =[      $swim4, f_walk5 ] {ai_walk(8);};
	QCPP_STATE(42.0f, G->f_walk5);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356783, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:44
void f_walk5 ()
{
	QCPP_ENTERF(5251, 3);
	// void() f_walk5  =[      $swim5, f_walk6 ] {ai_walk(8);};
	QCPP_STATE(43.0f, G->f_walk6);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356787, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:45
void f_walk6 ()
{
	QCPP_ENTERF(5252, 3);
	// void() f_walk6  =[      $swim6, f_walk7 ] {ai_walk(8);};
	QCPP_STATE(44.0f, G->f_walk7);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356791, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:46
void f_walk7 ()
{
	QCPP_ENTERF(5253, 3);
	// void() f_walk7  =[      $swim7, f_walk8 ] {ai_walk(8);};
	QCPP_STATE(45.0f, G->f_walk8);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356795, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:47
void f_walk8 ()
{
	QCPP_ENTERF(5254, 3);
	// void() f_walk8  =[      $swim8, f_walk9 ] {ai_walk(8);};
	QCPP_STATE(46.0f, G->f_walk9);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356799, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:48
void f_walk9 ()
{
	QCPP_ENTERF(5255, 3);
	// void() f_walk9  =[      $swim9, f_walk10  ] {ai_walk(8);};
	QCPP_STATE(47.0f, G->f_walk10);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356803, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:49
void f_walk10 ()
{
	QCPP_ENTERF(5256, 3);
	// void() f_walk10 =[      $swim10, f_walk11 ] {ai_walk(8);};
	QCPP_STATE(48.0f, G->f_walk11);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356807, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:50
void f_walk11 ()
{
	QCPP_ENTERF(5257, 3);
	// void() f_walk11 =[      $swim11, f_walk12 ] {ai_walk(8);};
	QCPP_STATE(49.0f, G->f_walk12);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356811, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:51
void f_walk12 ()
{
	QCPP_ENTERF(5258, 3);
	// void() f_walk12 =[      $swim12, f_walk13 ] {ai_walk(8);};
	QCPP_STATE(50.0f, G->f_walk13);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356815, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:52
void f_walk13 ()
{
	QCPP_ENTERF(5259, 3);
	// void() f_walk13 =[      $swim13, f_walk14 ] {ai_walk(8);};
	QCPP_STATE(51.0f, G->f_walk14);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356819, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:53
void f_walk14 ()
{
	QCPP_ENTERF(5260, 3);
	// void() f_walk14 =[      $swim14, f_walk15 ] {ai_walk(8);};
	QCPP_STATE(52.0f, G->f_walk15);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356823, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:54
void f_walk15 ()
{
	QCPP_ENTERF(5261, 3);
	// void() f_walk15 =[      $swim15, f_walk16 ] {ai_walk(8);};
	QCPP_STATE(53.0f, G->f_walk16);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356827, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:55
void f_walk16 ()
{
	QCPP_ENTERF(5262, 3);
	// void() f_walk16 =[      $swim16, f_walk17 ] {ai_walk(8);};
	QCPP_STATE(54.0f, G->f_walk17);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356831, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:56
void f_walk17 ()
{
	QCPP_ENTERF(5263, 3);
	// void() f_walk17 =[      $swim17, f_walk18 ] {ai_walk(8);};
	QCPP_STATE(55.0f, G->f_walk18);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356835, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:57
void f_walk18 ()
{
	QCPP_ENTERF(5264, 3);
	// void() f_walk18 =[      $swim18, f_walk1 ] {ai_walk(8);};
	QCPP_STATE(56.0f, G->f_walk1);
	F(OFS_PARM0) = 8.0f;
	QCPP_CALL(356839, 1, qct::ai_walk);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:59
void f_run1 ()
{
	QCPP_ENTERF(5265, 3);
	bool t0;
	// void() f_run1  =[      $swim1, f_run2 ] {ai_run(12);
	QCPP_STATE(39.0f, G->f_run2);
	qc::ai_run(12.0f);
	// if(random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "fish/idle.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(61965, "fish/idle.wav"), 1.0f, G->TRUE_);
	}
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:63
void f_run2 ()
{
	QCPP_ENTERF(5266, 3);
	// void() f_run2  =[      $swim3, f_run3 ] {ai_run(12);};
	QCPP_STATE(41.0f, G->f_run3);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(356856, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:64
void f_run3 ()
{
	QCPP_ENTERF(5267, 3);
	// void() f_run3  =[      $swim5, f_run4 ] {ai_run(12);};
	QCPP_STATE(43.0f, G->f_run4);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(356860, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:65
void f_run4 ()
{
	QCPP_ENTERF(5268, 3);
	// void() f_run4  =[      $swim7, f_run5 ] {ai_run(12);};
	QCPP_STATE(45.0f, G->f_run5);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(356864, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:66
void f_run5 ()
{
	QCPP_ENTERF(5269, 3);
	// void() f_run5  =[      $swim9, f_run6 ] {ai_run(12);};
	QCPP_STATE(47.0f, G->f_run6);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(356868, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:67
void f_run6 ()
{
	QCPP_ENTERF(5270, 3);
	// void() f_run6  =[      $swim11, f_run7 ] {ai_run(12);};
	QCPP_STATE(49.0f, G->f_run7);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(356872, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:68
void f_run7 ()
{
	QCPP_ENTERF(5271, 3);
	// void() f_run7  =[      $swim13, f_run8 ] {ai_run(12);};
	QCPP_STATE(51.0f, G->f_run8);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(356876, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:69
void f_run8 ()
{
	QCPP_ENTERF(5272, 3);
	// void() f_run8  =[      $swim15, f_run9 ] {ai_run(12);};
	QCPP_STATE(53.0f, G->f_run9);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(356880, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:70
void f_run9 ()
{
	QCPP_ENTERF(5273, 3);
	// void() f_run9  =[      $swim17, f_run1 ] {ai_run(12);};
	QCPP_STATE(55.0f, G->f_run1);
	F(OFS_PARM0) = 12.0f;
	QCPP_CALL(356884, 1, qct::ai_run);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:73
void fish_melee ()
{
	QCPP_ENTERF(5274, 2);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	// if(!self.enemy)
	if (!E(G->self)->enemy)
	{
		// return;        // removed before stroke
		QCPP_LEAVE(); return;
	}
	// delta = self.enemy.origin - self.origin;
	delta = E(E(G->self)->enemy)->origin - E(G->self)->origin;
	// if(!VR_MeleeBlow_Near(60, FALSE, FALSE))
	t0 = QI(qc::VR_MeleeBlow_Near(60.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		QCPP_LEAVE(); return;
	}
	// sound(self, CHAN_VOICE, "fish/bite.wav", 1, ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(61966, "fish/bite.wav"), 1.0f, G->TRUE_);
	// ldmg = (random() + random()) * 3;
	t0 = QI(qbi::random());
	t0 = QI(QF(t0) + qbi::random());
	ldmg = QF(t0) * 3.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage(QI(QF(E(G->self)->enemy)), G->self, G->self, ldmg);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:90
void f_attack1 ()
{
	QCPP_ENTERF(5275, 3);
	// void() f_attack1        =[      $attack1,       f_attack2 ] {ai_charge(10);};
	QCPP_STATE(0.0f, G->f_attack2);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356919, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:91
void f_attack2 ()
{
	QCPP_ENTERF(5276, 3);
	// void() f_attack2        =[      $attack2,       f_attack3 ] {ai_charge(10);};
	QCPP_STATE(1.0f, G->f_attack3);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356923, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:92
void f_attack3 ()
{
	QCPP_ENTERF(5277, 2);
	// void() f_attack3        =[      $attack3,       f_attack4 ] {fish_melee();};
	QCPP_STATE(2.0f, G->f_attack4);
	QCPP_CALL(356926, 0, qct::fish_melee);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:93
void f_attack4 ()
{
	QCPP_ENTERF(5278, 3);
	// void() f_attack4        =[      $attack4,       f_attack5 ] {ai_charge(10);};
	QCPP_STATE(3.0f, G->f_attack5);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356930, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:94
void f_attack5 ()
{
	QCPP_ENTERF(5279, 3);
	// void() f_attack5        =[      $attack5,       f_attack6 ] {ai_charge(10);};
	QCPP_STATE(4.0f, G->f_attack6);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356934, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:95
void f_attack6 ()
{
	QCPP_ENTERF(5280, 3);
	// void() f_attack6        =[      $attack6,       f_attack7 ] {ai_charge(10);};
	QCPP_STATE(5.0f, G->f_attack7);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356938, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:96
void f_attack7 ()
{
	QCPP_ENTERF(5281, 3);
	// void() f_attack7        =[      $attack7,       f_attack8 ] {ai_charge(10);};
	QCPP_STATE(6.0f, G->f_attack8);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356942, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:97
void f_attack8 ()
{
	QCPP_ENTERF(5282, 3);
	// void() f_attack8        =[      $attack8,       f_attack9 ] {ai_charge(10);};
	QCPP_STATE(7.0f, G->f_attack9);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356946, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:98
void f_attack9 ()
{
	QCPP_ENTERF(5283, 2);
	// void() f_attack9        =[      $attack9,       f_attack10] {fish_melee();};
	QCPP_STATE(8.0f, G->f_attack10);
	QCPP_CALL(356949, 0, qct::fish_melee);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:99
void f_attack10 ()
{
	QCPP_ENTERF(5284, 3);
	// void() f_attack10       =[      $attack10,      f_attack11] {ai_charge(10);};
	QCPP_STATE(9.0f, G->f_attack11);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356953, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:100
void f_attack11 ()
{
	QCPP_ENTERF(5285, 3);
	// void() f_attack11       =[      $attack11,      f_attack12] {ai_charge(10);};
	QCPP_STATE(10.0f, G->f_attack12);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356957, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:101
void f_attack12 ()
{
	QCPP_ENTERF(5286, 3);
	// void() f_attack12       =[      $attack12,      f_attack13] {ai_charge(10);};
	QCPP_STATE(11.0f, G->f_attack13);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356961, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:102
void f_attack13 ()
{
	QCPP_ENTERF(5287, 3);
	// void() f_attack13       =[      $attack13,      f_attack14] {ai_charge(10);};
	QCPP_STATE(12.0f, G->f_attack14);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356965, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:103
void f_attack14 ()
{
	QCPP_ENTERF(5288, 3);
	// void() f_attack14       =[      $attack14,      f_attack15] {ai_charge(10);};
	QCPP_STATE(13.0f, G->f_attack15);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356969, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:104
void f_attack15 ()
{
	QCPP_ENTERF(5289, 2);
	// void() f_attack15       =[      $attack15,      f_attack16] {fish_melee();};
	QCPP_STATE(14.0f, G->f_attack16);
	QCPP_CALL(356972, 0, qct::fish_melee);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:105
void f_attack16 ()
{
	QCPP_ENTERF(5290, 3);
	// void() f_attack16       =[      $attack16,      f_attack17] {ai_charge(10);};
	QCPP_STATE(15.0f, G->f_attack17);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356976, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:106
void f_attack17 ()
{
	QCPP_ENTERF(5291, 3);
	// void() f_attack17       =[      $attack17,      f_attack18] {ai_charge(10);};
	QCPP_STATE(16.0f, G->f_attack18);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356980, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:107
void f_attack18 ()
{
	QCPP_ENTERF(5292, 3);
	// void() f_attack18       =[      $attack18,      f_run1    ] {ai_charge(10);};
	QCPP_STATE(17.0f, G->f_run1);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(356984, 1, qct::ai_charge);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:109
void f_death1 ()
{
	QCPP_ENTERF(5293, 7);
	// void() f_death1 =[      $death1,        f_death2        ] {
	QCPP_STATE(18.0f, G->f_death2);
	// sound(self, CHAN_VOICE, "fish/death.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(61967, "fish/death.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(356992, 5, qct::sound);
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:112
void f_death2 ()
{
	QCPP_ENTERF(5294, 2);
	// void() f_death2 =[      $death2,        f_death3        ] {};
	QCPP_STATE(19.0f, G->f_death3);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:113
void f_death3 ()
{
	QCPP_ENTERF(5295, 2);
	// void() f_death3 =[      $death3,        f_death4        ] {};
	QCPP_STATE(20.0f, G->f_death4);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:114
void f_death4 ()
{
	QCPP_ENTERF(5296, 2);
	// void() f_death4 =[      $death4,        f_death5        ] {};
	QCPP_STATE(21.0f, G->f_death5);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:116
void f_death5 ()
{
	QCPP_ENTERF(5297, 4);
	// void() f_death5 =[      $death5,        f_death6        ] {self.solid = SOLID_NOT;};
	QCPP_STATE(22.0f, G->f_death6);
	QSETF(G->self, fld::solid, 357001, 0.0f);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:117
void f_death6 ()
{
	QCPP_ENTERF(5298, 2);
	// void() f_death6 =[      $death6,        f_death7        ] {};
	QCPP_STATE(23.0f, G->f_death7);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:118
void f_death7 ()
{
	QCPP_ENTERF(5299, 2);
	// void() f_death7 =[      $death7,        f_death8        ] {};
	QCPP_STATE(24.0f, G->f_death8);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:119
void f_death8 ()
{
	QCPP_ENTERF(5300, 2);
	// void() f_death8 =[      $death8,        f_death9        ] {};
	QCPP_STATE(25.0f, G->f_death9);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:120
void f_death9 ()
{
	QCPP_ENTERF(5301, 2);
	// void() f_death9 =[      $death9,        f_death10       ] {};
	QCPP_STATE(26.0f, G->f_death10);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:121
void f_death10 ()
{
	QCPP_ENTERF(5302, 2);
	// void() f_death10 =[      $death10,       f_death11       ] {};
	QCPP_STATE(27.0f, G->f_death11);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:122
void f_death11 ()
{
	QCPP_ENTERF(5303, 2);
	// void() f_death11 =[      $death11,       f_death12       ] {};
	QCPP_STATE(28.0f, G->f_death12);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:123
void f_death12 ()
{
	QCPP_ENTERF(5304, 2);
	// void() f_death12 =[      $death12,       f_death13       ] {};
	QCPP_STATE(29.0f, G->f_death13);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:124
void f_death13 ()
{
	QCPP_ENTERF(5305, 2);
	// void() f_death13 =[      $death13,       f_death14       ] {};
	QCPP_STATE(30.0f, G->f_death14);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:125
void f_death14 ()
{
	QCPP_ENTERF(5306, 2);
	// void() f_death14 =[      $death14,       f_death15       ] {};
	QCPP_STATE(31.0f, G->f_death15);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:126
void f_death15 ()
{
	QCPP_ENTERF(5307, 2);
	// void() f_death15 =[      $death15,       f_death16       ] {};
	QCPP_STATE(32.0f, G->f_death16);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:127
void f_death16 ()
{
	QCPP_ENTERF(5308, 2);
	// void() f_death16 =[      $death16,       f_death17       ] {};
	QCPP_STATE(33.0f, G->f_death17);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:128
void f_death17 ()
{
	QCPP_ENTERF(5309, 2);
	// void() f_death17 =[      $death17,       f_death18       ] {};
	QCPP_STATE(34.0f, G->f_death18);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:129
void f_death18 ()
{
	QCPP_ENTERF(5310, 2);
	// void() f_death18 =[      $death18,       f_death19       ] {};
	QCPP_STATE(35.0f, G->f_death19);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:130
void f_death19 ()
{
	QCPP_ENTERF(5311, 2);
	// void() f_death19 =[      $death19,       f_death20       ] {};
	QCPP_STATE(36.0f, G->f_death20);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:131
void f_death20 ()
{
	QCPP_ENTERF(5312, 2);
	// void() f_death20 =[      $death20,       f_death21       ] {};
	QCPP_STATE(37.0f, G->f_death21);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:134
void f_death21 ()
{
	QCPP_ENTERF(5313, 2);
	// void() f_death21 =[      $death21,       f_death21       ] {monster_check_remove_corpse();};
	QCPP_STATE(38.0f, G->f_death21);
	QCPP_CALL(357035, 0, qct::monster_check_remove_corpse);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:138
void fish_die ()
{
	QCPP_ENTERF(5314, 3);
	// if(self.health < -20)
	if (E(G->self)->health < -20.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), E(G->self)->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), E(G->self)->health);
		// self.think = SUB_Remove;
		QSETI(G->self, fld::think, 357055, G->SUB_Remove);
		// self.nextthink= time + 0.1;
		QSETF(G->self, fld::nextthink, 357058, G->time + 0.100000001f);
		// return;
		QCPP_LEAVE(); return;
	}
	// f_death1();
	qc::f_death1();
	// };
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:155
void f_pain1 ()
{
	QCPP_ENTERF(5315, 2);
	// void() f_pain1  =[      $pain1, f_pain2 ] {};
	QCPP_STATE(57.0f, G->f_pain2);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:156
void f_pain2 ()
{
	QCPP_ENTERF(5316, 3);
	// void() f_pain2  =[      $pain2, f_pain3 ] {ai_pain(6);};
	QCPP_STATE(58.0f, G->f_pain3);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(357067, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:157
void f_pain3 ()
{
	QCPP_ENTERF(5317, 3);
	// void() f_pain3  =[      $pain3, f_pain4 ] {ai_pain(6);};
	QCPP_STATE(59.0f, G->f_pain4);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(357071, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:158
void f_pain4 ()
{
	QCPP_ENTERF(5318, 3);
	// void() f_pain4  =[      $pain4, f_pain5 ] {ai_pain(6);};
	QCPP_STATE(60.0f, G->f_pain5);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(357075, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:159
void f_pain5 ()
{
	QCPP_ENTERF(5319, 3);
	// void() f_pain5  =[      $pain5, f_pain6 ] {ai_pain(6);};
	QCPP_STATE(61.0f, G->f_pain6);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(357079, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:160
void f_pain6 ()
{
	QCPP_ENTERF(5320, 3);
	// void() f_pain6  =[      $pain6, f_pain7 ] {ai_pain(6);};
	QCPP_STATE(62.0f, G->f_pain7);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(357083, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:161
void f_pain7 ()
{
	QCPP_ENTERF(5321, 3);
	// void() f_pain7  =[      $pain7, f_pain8 ] {ai_pain(6);};
	QCPP_STATE(63.0f, G->f_pain8);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(357087, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:162
void f_pain8 ()
{
	QCPP_ENTERF(5322, 3);
	// void() f_pain8  =[      $pain8, f_pain9 ] {ai_pain(6);};
	QCPP_STATE(64.0f, G->f_pain9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(357091, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:163
void f_pain9 ()
{
	QCPP_ENTERF(5323, 3);
	// void() f_pain9  =[      $pain9, f_run1 ] {ai_pain(6);};
	QCPP_STATE(65.0f, G->f_run1);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(357095, 1, qct::ai_pain);
	QCPP_LEAVE(); return;
}

// orig_mon_fish.qc:166
void fish_pain (int, float)
{
	QCPP_ENTERF(5324, 1);
	// f_pain1();
	qc::f_pain1();
	// };
	QCPP_LEAVE(); return;
}

/*QUAKED monster_fish (1 0 0) (-16 -16 -24) (16 16 24) Ambush
*/
// orig_mon_fish.qc:177
void monster_fish ()
{
	QCPP_ENTERF(5325, 1);
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model2("progs/fish.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55471, "progs/fish.mdl"));
	// precache_sound2("fish/death.wav");
	QBUILTIN(qb::precache_sound2, QSTR(61967, "fish/death.wav"));
	// precache_sound2("fish/bite.wav");
	QBUILTIN(qb::precache_sound2, QSTR(61966, "fish/bite.wav"));
	// precache_sound2("fish/idle.wav");
	QBUILTIN(qb::precache_sound2, QSTR(61965, "fish/idle.wav"));
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)E(G->self)->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !E(G->self)->cnt)
	{
		// self.cnt = -1;
		QSETF(G->self, fld::cnt, 357127, -1.0f);
	}
	// self.health = 25;
	QSETF(G->self, fld::health, 357129, 25.0f);
	// self.th_stand = f_stand1;
	QSETI(G->self, fld::th_stand, 357131, G->f_stand1);
	// self.th_walk = f_walk1;
	QSETI(G->self, fld::th_walk, 357133, G->f_walk1);
	// self.th_run = f_run1;
	QSETI(G->self, fld::th_run, 357135, G->f_run1);
	// self.th_die = fish_die;
	QSETI(G->self, fld::th_die, 357137, G->fish_die);
	// self.th_pain = fish_pain;
	QSETI(G->self, fld::th_pain, 357139, G->fish_pain);
	// self.th_melee = f_attack1;
	QSETI(G->self, fld::th_melee, 357141, G->f_attack1);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)E(G->self)->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = fish_start;
		QSETI(G->self, fld::use, 357151, G->fish_start);
		// return;
		QCPP_LEAVE(); return;
	}
	// self.solid = SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 357154, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	QSETF(G->self, fld::movetype, 357156, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/fish.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55471, "progs/fish.mdl"));
	// setsize(self, '-16 -16 -24', '16 16 24');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 24.0f));
	// swimmonster_start();
	qc::swimmonster_start();
	// };
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void f_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand1 ();
	QCPP_DONEG();
}
void f_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand2 ();
	QCPP_DONEG();
}
void f_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand3 ();
	QCPP_DONEG();
}
void f_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand4 ();
	QCPP_DONEG();
}
void f_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand5 ();
	QCPP_DONEG();
}
void f_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand6 ();
	QCPP_DONEG();
}
void f_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand7 ();
	QCPP_DONEG();
}
void f_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand8 ();
	QCPP_DONEG();
}
void f_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand9 ();
	QCPP_DONEG();
}
void f_stand10 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand10 ();
	QCPP_DONEG();
}
void f_stand11 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand11 ();
	QCPP_DONEG();
}
void f_stand12 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand12 ();
	QCPP_DONEG();
}
void f_stand13 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand13 ();
	QCPP_DONEG();
}
void f_stand14 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand14 ();
	QCPP_DONEG();
}
void f_stand15 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand15 ();
	QCPP_DONEG();
}
void f_stand16 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand16 ();
	QCPP_DONEG();
}
void f_stand17 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand17 ();
	QCPP_DONEG();
}
void f_stand18 ()
{
	float *const qg = qcvm->globals;
	qc::f_stand18 ();
	QCPP_DONEG();
}
void f_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk1 ();
	QCPP_DONEG();
}
void f_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk2 ();
	QCPP_DONEG();
}
void f_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk3 ();
	QCPP_DONEG();
}
void f_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk4 ();
	QCPP_DONEG();
}
void f_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk5 ();
	QCPP_DONEG();
}
void f_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk6 ();
	QCPP_DONEG();
}
void f_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk7 ();
	QCPP_DONEG();
}
void f_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk8 ();
	QCPP_DONEG();
}
void f_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk9 ();
	QCPP_DONEG();
}
void f_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk10 ();
	QCPP_DONEG();
}
void f_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk11 ();
	QCPP_DONEG();
}
void f_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk12 ();
	QCPP_DONEG();
}
void f_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk13 ();
	QCPP_DONEG();
}
void f_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk14 ();
	QCPP_DONEG();
}
void f_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk15 ();
	QCPP_DONEG();
}
void f_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk16 ();
	QCPP_DONEG();
}
void f_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk17 ();
	QCPP_DONEG();
}
void f_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::f_walk18 ();
	QCPP_DONEG();
}
void f_run1 ()
{
	float *const qg = qcvm->globals;
	qc::f_run1 ();
	QCPP_DONEG();
}
void f_run2 ()
{
	float *const qg = qcvm->globals;
	qc::f_run2 ();
	QCPP_DONEG();
}
void f_run3 ()
{
	float *const qg = qcvm->globals;
	qc::f_run3 ();
	QCPP_DONEG();
}
void f_run4 ()
{
	float *const qg = qcvm->globals;
	qc::f_run4 ();
	QCPP_DONEG();
}
void f_run5 ()
{
	float *const qg = qcvm->globals;
	qc::f_run5 ();
	QCPP_DONEG();
}
void f_run6 ()
{
	float *const qg = qcvm->globals;
	qc::f_run6 ();
	QCPP_DONEG();
}
void f_run7 ()
{
	float *const qg = qcvm->globals;
	qc::f_run7 ();
	QCPP_DONEG();
}
void f_run8 ()
{
	float *const qg = qcvm->globals;
	qc::f_run8 ();
	QCPP_DONEG();
}
void f_run9 ()
{
	float *const qg = qcvm->globals;
	qc::f_run9 ();
	QCPP_DONEG();
}
void fish_melee ()
{
	float *const qg = qcvm->globals;
	qc::fish_melee ();
	QCPP_DONEG();
}
void f_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack1 ();
	QCPP_DONEG();
}
void f_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack2 ();
	QCPP_DONEG();
}
void f_attack3 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack3 ();
	QCPP_DONEG();
}
void f_attack4 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack4 ();
	QCPP_DONEG();
}
void f_attack5 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack5 ();
	QCPP_DONEG();
}
void f_attack6 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack6 ();
	QCPP_DONEG();
}
void f_attack7 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack7 ();
	QCPP_DONEG();
}
void f_attack8 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack8 ();
	QCPP_DONEG();
}
void f_attack9 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack9 ();
	QCPP_DONEG();
}
void f_attack10 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack10 ();
	QCPP_DONEG();
}
void f_attack11 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack11 ();
	QCPP_DONEG();
}
void f_attack12 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack12 ();
	QCPP_DONEG();
}
void f_attack13 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack13 ();
	QCPP_DONEG();
}
void f_attack14 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack14 ();
	QCPP_DONEG();
}
void f_attack15 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack15 ();
	QCPP_DONEG();
}
void f_attack16 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack16 ();
	QCPP_DONEG();
}
void f_attack17 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack17 ();
	QCPP_DONEG();
}
void f_attack18 ()
{
	float *const qg = qcvm->globals;
	qc::f_attack18 ();
	QCPP_DONEG();
}
void f_death1 ()
{
	float *const qg = qcvm->globals;
	qc::f_death1 ();
	QCPP_DONEG();
}
void f_death2 ()
{
	float *const qg = qcvm->globals;
	qc::f_death2 ();
	QCPP_DONEG();
}
void f_death3 ()
{
	float *const qg = qcvm->globals;
	qc::f_death3 ();
	QCPP_DONEG();
}
void f_death4 ()
{
	float *const qg = qcvm->globals;
	qc::f_death4 ();
	QCPP_DONEG();
}
void f_death5 ()
{
	float *const qg = qcvm->globals;
	qc::f_death5 ();
	QCPP_DONEG();
}
void f_death6 ()
{
	float *const qg = qcvm->globals;
	qc::f_death6 ();
	QCPP_DONEG();
}
void f_death7 ()
{
	float *const qg = qcvm->globals;
	qc::f_death7 ();
	QCPP_DONEG();
}
void f_death8 ()
{
	float *const qg = qcvm->globals;
	qc::f_death8 ();
	QCPP_DONEG();
}
void f_death9 ()
{
	float *const qg = qcvm->globals;
	qc::f_death9 ();
	QCPP_DONEG();
}
void f_death10 ()
{
	float *const qg = qcvm->globals;
	qc::f_death10 ();
	QCPP_DONEG();
}
void f_death11 ()
{
	float *const qg = qcvm->globals;
	qc::f_death11 ();
	QCPP_DONEG();
}
void f_death12 ()
{
	float *const qg = qcvm->globals;
	qc::f_death12 ();
	QCPP_DONEG();
}
void f_death13 ()
{
	float *const qg = qcvm->globals;
	qc::f_death13 ();
	QCPP_DONEG();
}
void f_death14 ()
{
	float *const qg = qcvm->globals;
	qc::f_death14 ();
	QCPP_DONEG();
}
void f_death15 ()
{
	float *const qg = qcvm->globals;
	qc::f_death15 ();
	QCPP_DONEG();
}
void f_death16 ()
{
	float *const qg = qcvm->globals;
	qc::f_death16 ();
	QCPP_DONEG();
}
void f_death17 ()
{
	float *const qg = qcvm->globals;
	qc::f_death17 ();
	QCPP_DONEG();
}
void f_death18 ()
{
	float *const qg = qcvm->globals;
	qc::f_death18 ();
	QCPP_DONEG();
}
void f_death19 ()
{
	float *const qg = qcvm->globals;
	qc::f_death19 ();
	QCPP_DONEG();
}
void f_death20 ()
{
	float *const qg = qcvm->globals;
	qc::f_death20 ();
	QCPP_DONEG();
}
void f_death21 ()
{
	float *const qg = qcvm->globals;
	qc::f_death21 ();
	QCPP_DONEG();
}
void fish_die ()
{
	float *const qg = qcvm->globals;
	qc::fish_die ();
	QCPP_DONEG();
}
void f_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::f_pain1 ();
	QCPP_DONEG();
}
void f_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::f_pain2 ();
	QCPP_DONEG();
}
void f_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::f_pain3 ();
	QCPP_DONEG();
}
void f_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::f_pain4 ();
	QCPP_DONEG();
}
void f_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::f_pain5 ();
	QCPP_DONEG();
}
void f_pain6 ()
{
	float *const qg = qcvm->globals;
	qc::f_pain6 ();
	QCPP_DONEG();
}
void f_pain7 ()
{
	float *const qg = qcvm->globals;
	qc::f_pain7 ();
	QCPP_DONEG();
}
void f_pain8 ()
{
	float *const qg = qcvm->globals;
	qc::f_pain8 ();
	QCPP_DONEG();
}
void f_pain9 ()
{
	float *const qg = qcvm->globals;
	qc::f_pain9 ();
	QCPP_DONEG();
}
void fish_pain ()
{
	float *const qg = qcvm->globals;
	qc::fish_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void monster_fish ()
{
	float *const qg = qcvm->globals;
	qc::monster_fish ();
	QCPP_DONEG();
}
} // namespace qct
