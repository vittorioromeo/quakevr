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
#include "gview/orig_mon_fish.h"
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
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int f_stand1 = 5229;
constexpr int f_stand2 = 5230;
constexpr int f_stand3 = 5231;
constexpr int f_stand4 = 5232;
constexpr int f_stand5 = 5233;
constexpr int f_stand6 = 5234;
constexpr int f_stand7 = 5235;
constexpr int f_stand8 = 5236;
constexpr int f_stand9 = 5237;
constexpr int f_stand10 = 5238;
constexpr int f_stand11 = 5239;
constexpr int f_stand12 = 5240;
constexpr int f_stand13 = 5241;
constexpr int f_stand14 = 5242;
constexpr int f_stand15 = 5243;
constexpr int f_stand16 = 5244;
constexpr int f_stand17 = 5245;
constexpr int f_stand18 = 5246;
constexpr int f_walk1 = 5247;
constexpr int f_walk2 = 5248;
constexpr int f_walk3 = 5249;
constexpr int f_walk4 = 5250;
constexpr int f_walk5 = 5251;
constexpr int f_walk6 = 5252;
constexpr int f_walk7 = 5253;
constexpr int f_walk8 = 5254;
constexpr int f_walk9 = 5255;
constexpr int f_walk10 = 5256;
constexpr int f_walk11 = 5257;
constexpr int f_walk12 = 5258;
constexpr int f_walk13 = 5259;
constexpr int f_walk14 = 5260;
constexpr int f_walk15 = 5261;
constexpr int f_walk16 = 5262;
constexpr int f_walk17 = 5263;
constexpr int f_walk18 = 5264;
constexpr int f_run1 = 5265;
constexpr int f_run2 = 5266;
constexpr int f_run3 = 5267;
constexpr int f_run4 = 5268;
constexpr int f_run5 = 5269;
constexpr int f_run6 = 5270;
constexpr int f_run7 = 5271;
constexpr int f_run8 = 5272;
constexpr int f_run9 = 5273;
constexpr int fish_melee = 5274;
constexpr int f_attack1 = 5275;
constexpr int f_attack2 = 5276;
constexpr int f_attack3 = 5277;
constexpr int f_attack4 = 5278;
constexpr int f_attack5 = 5279;
constexpr int f_attack6 = 5280;
constexpr int f_attack7 = 5281;
constexpr int f_attack8 = 5282;
constexpr int f_attack9 = 5283;
constexpr int f_attack10 = 5284;
constexpr int f_attack11 = 5285;
constexpr int f_attack12 = 5286;
constexpr int f_attack13 = 5287;
constexpr int f_attack14 = 5288;
constexpr int f_attack15 = 5289;
constexpr int f_attack16 = 5290;
constexpr int f_attack17 = 5291;
constexpr int f_attack18 = 5292;
constexpr int f_death1 = 5293;
constexpr int f_death2 = 5294;
constexpr int f_death3 = 5295;
constexpr int f_death4 = 5296;
constexpr int f_death5 = 5297;
constexpr int f_death6 = 5298;
constexpr int f_death7 = 5299;
constexpr int f_death8 = 5300;
constexpr int f_death9 = 5301;
constexpr int f_death10 = 5302;
constexpr int f_death11 = 5303;
constexpr int f_death12 = 5304;
constexpr int f_death13 = 5305;
constexpr int f_death14 = 5306;
constexpr int f_death15 = 5307;
constexpr int f_death16 = 5308;
constexpr int f_death17 = 5309;
constexpr int f_death18 = 5310;
constexpr int f_death19 = 5311;
constexpr int f_death20 = 5312;
constexpr int f_death21 = 5313;
constexpr int fish_die = 5314;
constexpr int f_pain1 = 5315;
constexpr int f_pain2 = 5316;
constexpr int f_pain3 = 5317;
constexpr int f_pain4 = 5318;
constexpr int f_pain5 = 5319;
constexpr int f_pain6 = 5320;
constexpr int f_pain7 = 5321;
constexpr int f_pain8 = 5322;
constexpr int f_pain9 = 5323;
constexpr int fish_pain = 5324;
constexpr int monster_fish = 5325;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm fish_bite_wav {61966}; // "fish/bite.wav"
constexpr game::StrImm fish_death_wav {61967}; // "fish/death.wav"
constexpr game::StrImm fish_idle_wav {61965}; // "fish/idle.wav"
constexpr game::StrImm player_udeath_wav {53745}; // "player/udeath.wav"
constexpr game::StrImm progs_fish_mdl {55471}; // "progs/fish.mdl"
constexpr game::StrImm progs_gib1_mdl {53702}; // "progs/gib1.mdl"
constexpr game::StrImm progs_gib2_mdl {53703}; // "progs/gib2.mdl"
constexpr game::StrImm progs_gib3_mdl {53704}; // "progs/gib3.mdl"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
} // namespace

namespace qc
{

// orig_mon_fish.qc:21
void f_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand1);
	// void() f_stand1  =[      $swim1, f_stand2 ] {ai_stand();};
	game::self ().state (39.0f, G->f_stand2);
	qc::ai_stand ();
}

// orig_mon_fish.qc:22
void f_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand2);
	// void() f_stand2  =[      $swim2, f_stand3 ] {ai_stand();};
	game::self ().state (40.0f, G->f_stand3);
	qc::ai_stand ();
}

// orig_mon_fish.qc:23
void f_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand3);
	// void() f_stand3  =[      $swim3, f_stand4 ] {ai_stand();};
	game::self ().state (41.0f, G->f_stand4);
	qc::ai_stand ();
}

// orig_mon_fish.qc:24
void f_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand4);
	// void() f_stand4  =[      $swim4, f_stand5 ] {ai_stand();};
	game::self ().state (42.0f, G->f_stand5);
	qc::ai_stand ();
}

// orig_mon_fish.qc:25
void f_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand5);
	// void() f_stand5  =[      $swim5, f_stand6 ] {ai_stand();};
	game::self ().state (43.0f, G->f_stand6);
	qc::ai_stand ();
}

// orig_mon_fish.qc:26
void f_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand6);
	// void() f_stand6  =[      $swim6, f_stand7 ] {ai_stand();};
	game::self ().state (44.0f, G->f_stand7);
	qc::ai_stand ();
}

// orig_mon_fish.qc:27
void f_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand7);
	// void() f_stand7  =[      $swim7, f_stand8 ] {ai_stand();};
	game::self ().state (45.0f, G->f_stand8);
	qc::ai_stand ();
}

// orig_mon_fish.qc:28
void f_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand8);
	// void() f_stand8  =[      $swim8, f_stand9 ] {ai_stand();};
	game::self ().state (46.0f, G->f_stand9);
	qc::ai_stand ();
}

// orig_mon_fish.qc:29
void f_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand9);
	// void() f_stand9  =[      $swim9, f_stand10  ] {ai_stand();};
	game::self ().state (47.0f, G->f_stand10);
	qc::ai_stand ();
}

// orig_mon_fish.qc:30
void f_stand10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand10);
	// void() f_stand10 =[      $swim10, f_stand11 ] {ai_stand();};
	game::self ().state (48.0f, G->f_stand11);
	qc::ai_stand ();
}

// orig_mon_fish.qc:31
void f_stand11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand11);
	// void() f_stand11 =[      $swim11, f_stand12 ] {ai_stand();};
	game::self ().state (49.0f, G->f_stand12);
	qc::ai_stand ();
}

// orig_mon_fish.qc:32
void f_stand12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand12);
	// void() f_stand12 =[      $swim12, f_stand13 ] {ai_stand();};
	game::self ().state (50.0f, G->f_stand13);
	qc::ai_stand ();
}

// orig_mon_fish.qc:33
void f_stand13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand13);
	// void() f_stand13 =[      $swim13, f_stand14 ] {ai_stand();};
	game::self ().state (51.0f, G->f_stand14);
	qc::ai_stand ();
}

// orig_mon_fish.qc:34
void f_stand14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand14);
	// void() f_stand14 =[      $swim14, f_stand15 ] {ai_stand();};
	game::self ().state (52.0f, G->f_stand15);
	qc::ai_stand ();
}

// orig_mon_fish.qc:35
void f_stand15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand15);
	// void() f_stand15 =[      $swim15, f_stand16 ] {ai_stand();};
	game::self ().state (53.0f, G->f_stand16);
	qc::ai_stand ();
}

// orig_mon_fish.qc:36
void f_stand16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand16);
	// void() f_stand16 =[      $swim16, f_stand17 ] {ai_stand();};
	game::self ().state (54.0f, G->f_stand17);
	qc::ai_stand ();
}

// orig_mon_fish.qc:37
void f_stand17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand17);
	// void() f_stand17 =[      $swim17, f_stand18 ] {ai_stand();};
	game::self ().state (55.0f, G->f_stand18);
	qc::ai_stand ();
}

// orig_mon_fish.qc:38
void f_stand18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_stand18);
	// void() f_stand18 =[      $swim18, f_stand1 ] {ai_stand();};
	game::self ().state (56.0f, G->f_stand1);
	qc::ai_stand ();
}

// orig_mon_fish.qc:40
void f_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk1);
	// void() f_walk1  =[      $swim1, f_walk2 ] {ai_walk(8);};
	game::self ().state (39.0f, G->f_walk2);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:41
void f_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk2);
	// void() f_walk2  =[      $swim2, f_walk3 ] {ai_walk(8);};
	game::self ().state (40.0f, G->f_walk3);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:42
void f_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk3);
	// void() f_walk3  =[      $swim3, f_walk4 ] {ai_walk(8);};
	game::self ().state (41.0f, G->f_walk4);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:43
void f_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk4);
	// void() f_walk4  =[      $swim4, f_walk5 ] {ai_walk(8);};
	game::self ().state (42.0f, G->f_walk5);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:44
void f_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk5);
	// void() f_walk5  =[      $swim5, f_walk6 ] {ai_walk(8);};
	game::self ().state (43.0f, G->f_walk6);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:45
void f_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk6);
	// void() f_walk6  =[      $swim6, f_walk7 ] {ai_walk(8);};
	game::self ().state (44.0f, G->f_walk7);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:46
void f_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk7);
	// void() f_walk7  =[      $swim7, f_walk8 ] {ai_walk(8);};
	game::self ().state (45.0f, G->f_walk8);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:47
void f_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk8);
	// void() f_walk8  =[      $swim8, f_walk9 ] {ai_walk(8);};
	game::self ().state (46.0f, G->f_walk9);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:48
void f_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk9);
	// void() f_walk9  =[      $swim9, f_walk10  ] {ai_walk(8);};
	game::self ().state (47.0f, G->f_walk10);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:49
void f_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk10);
	// void() f_walk10 =[      $swim10, f_walk11 ] {ai_walk(8);};
	game::self ().state (48.0f, G->f_walk11);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:50
void f_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk11);
	// void() f_walk11 =[      $swim11, f_walk12 ] {ai_walk(8);};
	game::self ().state (49.0f, G->f_walk12);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:51
void f_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk12);
	// void() f_walk12 =[      $swim12, f_walk13 ] {ai_walk(8);};
	game::self ().state (50.0f, G->f_walk13);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:52
void f_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk13);
	// void() f_walk13 =[      $swim13, f_walk14 ] {ai_walk(8);};
	game::self ().state (51.0f, G->f_walk14);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:53
void f_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk14);
	// void() f_walk14 =[      $swim14, f_walk15 ] {ai_walk(8);};
	game::self ().state (52.0f, G->f_walk15);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:54
void f_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk15);
	// void() f_walk15 =[      $swim15, f_walk16 ] {ai_walk(8);};
	game::self ().state (53.0f, G->f_walk16);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:55
void f_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk16);
	// void() f_walk16 =[      $swim16, f_walk17 ] {ai_walk(8);};
	game::self ().state (54.0f, G->f_walk17);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:56
void f_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk17);
	// void() f_walk17 =[      $swim17, f_walk18 ] {ai_walk(8);};
	game::self ().state (55.0f, G->f_walk18);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:57
void f_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_walk18);
	// void() f_walk18 =[      $swim18, f_walk1 ] {ai_walk(8);};
	game::self ().state (56.0f, G->f_walk1);
	qc::ai_walk (8.0f);
}

// orig_mon_fish.qc:59
void f_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_run1);
	bool t0;
	// void() f_run1  =[      $swim1, f_run2 ] {ai_run(12);
	game::self ().state (39.0f, G->f_run2);
	qc::ai_run (12.0f);
	// if(random() < 0.5)
	t0 = qbi::random () < 0.5f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "fish/idle.wav", 1, ATTN_NORM);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::fish_idle_wav, 1.0f, G->TRUE_);
	}
	// };
}

// orig_mon_fish.qc:63
void f_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_run2);
	// void() f_run2  =[      $swim3, f_run3 ] {ai_run(12);};
	game::self ().state (41.0f, G->f_run3);
	qc::ai_run (12.0f);
}

// orig_mon_fish.qc:64
void f_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_run3);
	// void() f_run3  =[      $swim5, f_run4 ] {ai_run(12);};
	game::self ().state (43.0f, G->f_run4);
	qc::ai_run (12.0f);
}

// orig_mon_fish.qc:65
void f_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_run4);
	// void() f_run4  =[      $swim7, f_run5 ] {ai_run(12);};
	game::self ().state (45.0f, G->f_run5);
	qc::ai_run (12.0f);
}

// orig_mon_fish.qc:66
void f_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_run5);
	// void() f_run5  =[      $swim9, f_run6 ] {ai_run(12);};
	game::self ().state (47.0f, G->f_run6);
	qc::ai_run (12.0f);
}

// orig_mon_fish.qc:67
void f_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_run6);
	// void() f_run6  =[      $swim11, f_run7 ] {ai_run(12);};
	game::self ().state (49.0f, G->f_run7);
	qc::ai_run (12.0f);
}

// orig_mon_fish.qc:68
void f_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_run7);
	// void() f_run7  =[      $swim13, f_run8 ] {ai_run(12);};
	game::self ().state (51.0f, G->f_run8);
	qc::ai_run (12.0f);
}

// orig_mon_fish.qc:69
void f_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_run8);
	// void() f_run8  =[      $swim15, f_run9 ] {ai_run(12);};
	game::self ().state (53.0f, G->f_run9);
	qc::ai_run (12.0f);
}

// orig_mon_fish.qc:70
void f_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_run9);
	// void() f_run9  =[      $swim17, f_run1 ] {ai_run(12);};
	game::self ().state (55.0f, G->f_run1);
	qc::ai_run (12.0f);
}

// orig_mon_fish.qc:73
void fish_melee ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::fish_melee);
	float ldmg;
	int t0;
	[[maybe_unused]] glm::vec3 delta;
	// if(!self.enemy)
	if (!E (G->self)->enemy)
	{
		// return;        // removed before stroke
		return;
	}
	// delta = self.enemy.origin - self.origin;
	delta = E (E (G->self)->enemy)->origin - E (G->self)->origin;
	// if(!VR_MeleeBlow_Near(60, FALSE, FALSE))
	t0 = QI (qc::VR_MeleeBlow_Near (game::self (), 60.0f, G->cVR_OffHand, G->cVR_OffHand));
	if (!t0)
	{
		// return; // QVR: (reach, melee arc: fight.qc VR_MeleeBlow)
		return;
	}
	// sound(self, CHAN_VOICE, "fish/bite.wav", 1, ATTN_NORM);
	qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::fish_bite_wav, 1.0f, G->TRUE_);
	// ldmg = (random() + random()) * 3;
	t0 = QI (qbi::random ());
	t0 = QI (QF (t0) + qbi::random ());
	ldmg = QF (t0) * 3.0f;
	// T_Damage(self.enemy, self, self, ldmg);
	qc::T_Damage (Ent (QI (E (G->self)->enemy.bits ())), G->self, G->self, ldmg);
	// };
}

// orig_mon_fish.qc:90
void f_attack1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack1);
	// void() f_attack1        =[      $attack1,       f_attack2 ] {ai_charge(10);};
	self.state (0.0f, G->f_attack2);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:91
void f_attack2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack2);
	// void() f_attack2        =[      $attack2,       f_attack3 ] {ai_charge(10);};
	self.state (1.0f, G->f_attack3);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:92
void f_attack3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack3);
	// void() f_attack3        =[      $attack3,       f_attack4 ] {fish_melee();};
	game::self ().state (2.0f, G->f_attack4);
	qc::fish_melee ();
}

// orig_mon_fish.qc:93
void f_attack4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack4);
	// void() f_attack4        =[      $attack4,       f_attack5 ] {ai_charge(10);};
	self.state (3.0f, G->f_attack5);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:94
void f_attack5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack5);
	// void() f_attack5        =[      $attack5,       f_attack6 ] {ai_charge(10);};
	self.state (4.0f, G->f_attack6);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:95
void f_attack6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack6);
	// void() f_attack6        =[      $attack6,       f_attack7 ] {ai_charge(10);};
	self.state (5.0f, G->f_attack7);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:96
void f_attack7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack7);
	// void() f_attack7        =[      $attack7,       f_attack8 ] {ai_charge(10);};
	self.state (6.0f, G->f_attack8);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:97
void f_attack8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack8);
	// void() f_attack8        =[      $attack8,       f_attack9 ] {ai_charge(10);};
	self.state (7.0f, G->f_attack9);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:98
void f_attack9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack9);
	// void() f_attack9        =[      $attack9,       f_attack10] {fish_melee();};
	game::self ().state (8.0f, G->f_attack10);
	qc::fish_melee ();
}

// orig_mon_fish.qc:99
void f_attack10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack10);
	// void() f_attack10       =[      $attack10,      f_attack11] {ai_charge(10);};
	self.state (9.0f, G->f_attack11);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:100
void f_attack11 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack11);
	// void() f_attack11       =[      $attack11,      f_attack12] {ai_charge(10);};
	self.state (10.0f, G->f_attack12);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:101
void f_attack12 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack12);
	// void() f_attack12       =[      $attack12,      f_attack13] {ai_charge(10);};
	self.state (11.0f, G->f_attack13);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:102
void f_attack13 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack13);
	// void() f_attack13       =[      $attack13,      f_attack14] {ai_charge(10);};
	self.state (12.0f, G->f_attack14);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:103
void f_attack14 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack14);
	// void() f_attack14       =[      $attack14,      f_attack15] {ai_charge(10);};
	self.state (13.0f, G->f_attack15);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:104
void f_attack15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack15);
	// void() f_attack15       =[      $attack15,      f_attack16] {fish_melee();};
	game::self ().state (14.0f, G->f_attack16);
	qc::fish_melee ();
}

// orig_mon_fish.qc:105
void f_attack16 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack16);
	// void() f_attack16       =[      $attack16,      f_attack17] {ai_charge(10);};
	self.state (15.0f, G->f_attack17);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:106
void f_attack17 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack17);
	// void() f_attack17       =[      $attack17,      f_attack18] {ai_charge(10);};
	self.state (16.0f, G->f_attack18);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:107
void f_attack18 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_attack18);
	// void() f_attack18       =[      $attack18,      f_run1    ] {ai_charge(10);};
	self.state (17.0f, G->f_run1);
	qc::ai_charge (self, 10.0f);
}

// orig_mon_fish.qc:109
void f_death1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death1);
	// void() f_death1 =[      $death1,        f_death2        ] {
	self.state (18.0f, G->f_death2);
	// sound(self, CHAN_VOICE, "fish/death.wav", 1, ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::fish_death_wav, 1.0f, G->TRUE_);
	// };
}

// orig_mon_fish.qc:112
void f_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death2);
	// void() f_death2 =[      $death2,        f_death3        ] {};
	game::self ().state (19.0f, G->f_death3);
}

// orig_mon_fish.qc:113
void f_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death3);
	// void() f_death3 =[      $death3,        f_death4        ] {};
	game::self ().state (20.0f, G->f_death4);
}

// orig_mon_fish.qc:114
void f_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death4);
	// void() f_death4 =[      $death4,        f_death5        ] {};
	game::self ().state (21.0f, G->f_death5);
}

// orig_mon_fish.qc:116
void f_death5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death5);
	// void() f_death5 =[      $death5,        f_death6        ] {self.solid = SOLID_NOT;};
	self.state (22.0f, G->f_death6);
	self.set (&qfields::solid, 0.0f);
}

// orig_mon_fish.qc:117
void f_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death6);
	// void() f_death6 =[      $death6,        f_death7        ] {};
	game::self ().state (23.0f, G->f_death7);
}

// orig_mon_fish.qc:118
void f_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death7);
	// void() f_death7 =[      $death7,        f_death8        ] {};
	game::self ().state (24.0f, G->f_death8);
}

// orig_mon_fish.qc:119
void f_death8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death8);
	// void() f_death8 =[      $death8,        f_death9        ] {};
	game::self ().state (25.0f, G->f_death9);
}

// orig_mon_fish.qc:120
void f_death9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death9);
	// void() f_death9 =[      $death9,        f_death10       ] {};
	game::self ().state (26.0f, G->f_death10);
}

// orig_mon_fish.qc:121
void f_death10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death10);
	// void() f_death10 =[      $death10,       f_death11       ] {};
	game::self ().state (27.0f, G->f_death11);
}

// orig_mon_fish.qc:122
void f_death11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death11);
	// void() f_death11 =[      $death11,       f_death12       ] {};
	game::self ().state (28.0f, G->f_death12);
}

// orig_mon_fish.qc:123
void f_death12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death12);
	// void() f_death12 =[      $death12,       f_death13       ] {};
	game::self ().state (29.0f, G->f_death13);
}

// orig_mon_fish.qc:124
void f_death13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death13);
	// void() f_death13 =[      $death13,       f_death14       ] {};
	game::self ().state (30.0f, G->f_death14);
}

// orig_mon_fish.qc:125
void f_death14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death14);
	// void() f_death14 =[      $death14,       f_death15       ] {};
	game::self ().state (31.0f, G->f_death15);
}

// orig_mon_fish.qc:126
void f_death15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death15);
	// void() f_death15 =[      $death15,       f_death16       ] {};
	game::self ().state (32.0f, G->f_death16);
}

// orig_mon_fish.qc:127
void f_death16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death16);
	// void() f_death16 =[      $death16,       f_death17       ] {};
	game::self ().state (33.0f, G->f_death17);
}

// orig_mon_fish.qc:128
void f_death17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death17);
	// void() f_death17 =[      $death17,       f_death18       ] {};
	game::self ().state (34.0f, G->f_death18);
}

// orig_mon_fish.qc:129
void f_death18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death18);
	// void() f_death18 =[      $death18,       f_death19       ] {};
	game::self ().state (35.0f, G->f_death19);
}

// orig_mon_fish.qc:130
void f_death19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death19);
	// void() f_death19 =[      $death19,       f_death20       ] {};
	game::self ().state (36.0f, G->f_death20);
}

// orig_mon_fish.qc:131
void f_death20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death20);
	// void() f_death20 =[      $death20,       f_death21       ] {};
	game::self ().state (37.0f, G->f_death21);
}

// orig_mon_fish.qc:134
void f_death21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_death21);
	// void() f_death21 =[      $death21,       f_death21       ] {monster_check_remove_corpse();};
	game::self ().state (38.0f, G->f_death21);
	qc::monster_check_remove_corpse ();
}

// orig_mon_fish.qc:138
void fish_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::fish_die);
	// if(self.health < -20)
	if (self->health < -20.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound (self, G->VR_ATT_DAGGER_, qstr::player_udeath_wav, 1.0f, G->TRUE_);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib1_mdl, self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib2_mdl, self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib (self, qstr::progs_gib3_mdl, self->health);
		// self.think = SUB_Remove;
		self.set (&qfields::think, G->SUB_Remove);
		// self.nextthink= time + 0.1;
		self.set (&qfields::nextthink, G->time + 0.100000001f);
		// return;
		return;
	}
	// f_death1();
	qc::f_death1 (self);
	// };
}

// orig_mon_fish.qc:155
void f_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_pain1);
	// void() f_pain1  =[      $pain1, f_pain2 ] {};
	game::self ().state (57.0f, G->f_pain2);
}

// orig_mon_fish.qc:156
void f_pain2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_pain2);
	// void() f_pain2  =[      $pain2, f_pain3 ] {ai_pain(6);};
	self.state (58.0f, G->f_pain3);
	qc::ai_pain (self, 6.0f);
}

// orig_mon_fish.qc:157
void f_pain3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_pain3);
	// void() f_pain3  =[      $pain3, f_pain4 ] {ai_pain(6);};
	self.state (59.0f, G->f_pain4);
	qc::ai_pain (self, 6.0f);
}

// orig_mon_fish.qc:158
void f_pain4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_pain4);
	// void() f_pain4  =[      $pain4, f_pain5 ] {ai_pain(6);};
	self.state (60.0f, G->f_pain5);
	qc::ai_pain (self, 6.0f);
}

// orig_mon_fish.qc:159
void f_pain5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_pain5);
	// void() f_pain5  =[      $pain5, f_pain6 ] {ai_pain(6);};
	self.state (61.0f, G->f_pain6);
	qc::ai_pain (self, 6.0f);
}

// orig_mon_fish.qc:160
void f_pain6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_pain6);
	// void() f_pain6  =[      $pain6, f_pain7 ] {ai_pain(6);};
	self.state (62.0f, G->f_pain7);
	qc::ai_pain (self, 6.0f);
}

// orig_mon_fish.qc:161
void f_pain7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_pain7);
	// void() f_pain7  =[      $pain7, f_pain8 ] {ai_pain(6);};
	self.state (63.0f, G->f_pain8);
	qc::ai_pain (self, 6.0f);
}

// orig_mon_fish.qc:162
void f_pain8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_pain8);
	// void() f_pain8  =[      $pain8, f_pain9 ] {ai_pain(6);};
	self.state (64.0f, G->f_pain9);
	qc::ai_pain (self, 6.0f);
}

// orig_mon_fish.qc:163
void f_pain9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::f_pain9);
	// void() f_pain9  =[      $pain9, f_run1 ] {ai_pain(6);};
	self.state (65.0f, G->f_run1);
	qc::ai_pain (self, 6.0f);
}

// orig_mon_fish.qc:166
void fish_pain (Ent, float)
{
	const FnFrame frame (fnum::fish_pain);
	// f_pain1();
	qc::f_pain1 ();
	// };
}

/*QUAKED monster_fish (1 0 0) (-16 -16 -24) (16 16 24) Ambush
*/
// orig_mon_fish.qc:177
void monster_fish (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_fish);
	float t1 = F (86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited (self) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (self);
		// return;
		return;
	}
	// precache_model2("progs/fish.mdl");
	bi::precache_model2 (qstr::progs_fish_mdl);
	// precache_sound2("fish/death.wav");
	bi::precache_sound2 (qstr::fish_death_wav);
	// precache_sound2("fish/bite.wav");
	bi::precache_sound2 (qstr::fish_bite_wav);
	// precache_sound2("fish/idle.wav");
	bi::precache_sound2 (qstr::fish_idle_wav);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt) {
	t0 = !qc::VR_OtherFlags ();
	if (QI (t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !self->cnt)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 25;
	self.set (&qfields::health, 25.0f);
	// self.th_stand = f_stand1;
	self.set (&qfields::th_stand, G->f_stand1);
	// self.th_walk = f_walk1;
	self.set (&qfields::th_walk, G->f_walk1);
	// self.th_run = f_run1;
	self.set (&qfields::th_run, G->f_run1);
	// self.th_die = fish_die;
	self.set (&qfields::th_die, G->fish_die);
	// self.th_pain = fish_pain;
	self.set (&qfields::th_pain, G->fish_pain);
	// self.th_melee = f_attack1;
	self.set (&qfields::th_melee, G->f_attack1);
	// monster_add_to_counter();
	qc::monster_add_to_counter (self);
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags () && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = fish_start;
		self.set (&qfields::use, G->fish_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/fish.mdl");
	bi::setmodel (self, qstr::progs_fish_mdl);
	// setsize(self, '-16 -16 -24', '16 16 24');
	bi::setsize (self, glm::vec3 (-16.0f, -16.0f, -24.0f), glm::vec3 (16.0f, 16.0f, 24.0f));
	// swimmonster_start();
	qc::swimmonster_start (self);
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void f_stand1 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand1 ();
	QCPP_DONEG ();
}
void f_stand2 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand2 ();
	QCPP_DONEG ();
}
void f_stand3 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand3 ();
	QCPP_DONEG ();
}
void f_stand4 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand4 ();
	QCPP_DONEG ();
}
void f_stand5 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand5 ();
	QCPP_DONEG ();
}
void f_stand6 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand6 ();
	QCPP_DONEG ();
}
void f_stand7 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand7 ();
	QCPP_DONEG ();
}
void f_stand8 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand8 ();
	QCPP_DONEG ();
}
void f_stand9 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand9 ();
	QCPP_DONEG ();
}
void f_stand10 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand10 ();
	QCPP_DONEG ();
}
void f_stand11 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand11 ();
	QCPP_DONEG ();
}
void f_stand12 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand12 ();
	QCPP_DONEG ();
}
void f_stand13 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand13 ();
	QCPP_DONEG ();
}
void f_stand14 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand14 ();
	QCPP_DONEG ();
}
void f_stand15 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand15 ();
	QCPP_DONEG ();
}
void f_stand16 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand16 ();
	QCPP_DONEG ();
}
void f_stand17 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand17 ();
	QCPP_DONEG ();
}
void f_stand18 ()
{
	float* const qg = qcvm->globals;
	qc::f_stand18 ();
	QCPP_DONEG ();
}
void f_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk1 ();
	QCPP_DONEG ();
}
void f_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk2 ();
	QCPP_DONEG ();
}
void f_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk3 ();
	QCPP_DONEG ();
}
void f_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk4 ();
	QCPP_DONEG ();
}
void f_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk5 ();
	QCPP_DONEG ();
}
void f_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk6 ();
	QCPP_DONEG ();
}
void f_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk7 ();
	QCPP_DONEG ();
}
void f_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk8 ();
	QCPP_DONEG ();
}
void f_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk9 ();
	QCPP_DONEG ();
}
void f_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk10 ();
	QCPP_DONEG ();
}
void f_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk11 ();
	QCPP_DONEG ();
}
void f_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk12 ();
	QCPP_DONEG ();
}
void f_walk13 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk13 ();
	QCPP_DONEG ();
}
void f_walk14 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk14 ();
	QCPP_DONEG ();
}
void f_walk15 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk15 ();
	QCPP_DONEG ();
}
void f_walk16 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk16 ();
	QCPP_DONEG ();
}
void f_walk17 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk17 ();
	QCPP_DONEG ();
}
void f_walk18 ()
{
	float* const qg = qcvm->globals;
	qc::f_walk18 ();
	QCPP_DONEG ();
}
void f_run1 ()
{
	float* const qg = qcvm->globals;
	qc::f_run1 ();
	QCPP_DONEG ();
}
void f_run2 ()
{
	float* const qg = qcvm->globals;
	qc::f_run2 ();
	QCPP_DONEG ();
}
void f_run3 ()
{
	float* const qg = qcvm->globals;
	qc::f_run3 ();
	QCPP_DONEG ();
}
void f_run4 ()
{
	float* const qg = qcvm->globals;
	qc::f_run4 ();
	QCPP_DONEG ();
}
void f_run5 ()
{
	float* const qg = qcvm->globals;
	qc::f_run5 ();
	QCPP_DONEG ();
}
void f_run6 ()
{
	float* const qg = qcvm->globals;
	qc::f_run6 ();
	QCPP_DONEG ();
}
void f_run7 ()
{
	float* const qg = qcvm->globals;
	qc::f_run7 ();
	QCPP_DONEG ();
}
void f_run8 ()
{
	float* const qg = qcvm->globals;
	qc::f_run8 ();
	QCPP_DONEG ();
}
void f_run9 ()
{
	float* const qg = qcvm->globals;
	qc::f_run9 ();
	QCPP_DONEG ();
}
void fish_melee ()
{
	float* const qg = qcvm->globals;
	qc::fish_melee ();
	QCPP_DONEG ();
}
void f_attack1 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack1 (game::self ());
	QCPP_DONEG ();
}
void f_attack2 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack2 (game::self ());
	QCPP_DONEG ();
}
void f_attack3 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack3 ();
	QCPP_DONEG ();
}
void f_attack4 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack4 (game::self ());
	QCPP_DONEG ();
}
void f_attack5 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack5 (game::self ());
	QCPP_DONEG ();
}
void f_attack6 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack6 (game::self ());
	QCPP_DONEG ();
}
void f_attack7 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack7 (game::self ());
	QCPP_DONEG ();
}
void f_attack8 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack8 (game::self ());
	QCPP_DONEG ();
}
void f_attack9 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack9 ();
	QCPP_DONEG ();
}
void f_attack10 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack10 (game::self ());
	QCPP_DONEG ();
}
void f_attack11 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack11 (game::self ());
	QCPP_DONEG ();
}
void f_attack12 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack12 (game::self ());
	QCPP_DONEG ();
}
void f_attack13 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack13 (game::self ());
	QCPP_DONEG ();
}
void f_attack14 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack14 (game::self ());
	QCPP_DONEG ();
}
void f_attack15 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack15 ();
	QCPP_DONEG ();
}
void f_attack16 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack16 (game::self ());
	QCPP_DONEG ();
}
void f_attack17 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack17 (game::self ());
	QCPP_DONEG ();
}
void f_attack18 ()
{
	float* const qg = qcvm->globals;
	qc::f_attack18 (game::self ());
	QCPP_DONEG ();
}
void f_death1 ()
{
	float* const qg = qcvm->globals;
	qc::f_death1 (game::self ());
	QCPP_DONEG ();
}
void f_death2 ()
{
	float* const qg = qcvm->globals;
	qc::f_death2 ();
	QCPP_DONEG ();
}
void f_death3 ()
{
	float* const qg = qcvm->globals;
	qc::f_death3 ();
	QCPP_DONEG ();
}
void f_death4 ()
{
	float* const qg = qcvm->globals;
	qc::f_death4 ();
	QCPP_DONEG ();
}
void f_death5 ()
{
	float* const qg = qcvm->globals;
	qc::f_death5 (game::self ());
	QCPP_DONEG ();
}
void f_death6 ()
{
	float* const qg = qcvm->globals;
	qc::f_death6 ();
	QCPP_DONEG ();
}
void f_death7 ()
{
	float* const qg = qcvm->globals;
	qc::f_death7 ();
	QCPP_DONEG ();
}
void f_death8 ()
{
	float* const qg = qcvm->globals;
	qc::f_death8 ();
	QCPP_DONEG ();
}
void f_death9 ()
{
	float* const qg = qcvm->globals;
	qc::f_death9 ();
	QCPP_DONEG ();
}
void f_death10 ()
{
	float* const qg = qcvm->globals;
	qc::f_death10 ();
	QCPP_DONEG ();
}
void f_death11 ()
{
	float* const qg = qcvm->globals;
	qc::f_death11 ();
	QCPP_DONEG ();
}
void f_death12 ()
{
	float* const qg = qcvm->globals;
	qc::f_death12 ();
	QCPP_DONEG ();
}
void f_death13 ()
{
	float* const qg = qcvm->globals;
	qc::f_death13 ();
	QCPP_DONEG ();
}
void f_death14 ()
{
	float* const qg = qcvm->globals;
	qc::f_death14 ();
	QCPP_DONEG ();
}
void f_death15 ()
{
	float* const qg = qcvm->globals;
	qc::f_death15 ();
	QCPP_DONEG ();
}
void f_death16 ()
{
	float* const qg = qcvm->globals;
	qc::f_death16 ();
	QCPP_DONEG ();
}
void f_death17 ()
{
	float* const qg = qcvm->globals;
	qc::f_death17 ();
	QCPP_DONEG ();
}
void f_death18 ()
{
	float* const qg = qcvm->globals;
	qc::f_death18 ();
	QCPP_DONEG ();
}
void f_death19 ()
{
	float* const qg = qcvm->globals;
	qc::f_death19 ();
	QCPP_DONEG ();
}
void f_death20 ()
{
	float* const qg = qcvm->globals;
	qc::f_death20 ();
	QCPP_DONEG ();
}
void f_death21 ()
{
	float* const qg = qcvm->globals;
	qc::f_death21 ();
	QCPP_DONEG ();
}
void fish_die ()
{
	float* const qg = qcvm->globals;
	qc::fish_die (game::self ());
	QCPP_DONEG ();
}
void f_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::f_pain1 ();
	QCPP_DONEG ();
}
void f_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::f_pain2 (game::self ());
	QCPP_DONEG ();
}
void f_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::f_pain3 (game::self ());
	QCPP_DONEG ();
}
void f_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::f_pain4 (game::self ());
	QCPP_DONEG ();
}
void f_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::f_pain5 (game::self ());
	QCPP_DONEG ();
}
void f_pain6 ()
{
	float* const qg = qcvm->globals;
	qc::f_pain6 (game::self ());
	QCPP_DONEG ();
}
void f_pain7 ()
{
	float* const qg = qcvm->globals;
	qc::f_pain7 (game::self ());
	QCPP_DONEG ();
}
void f_pain8 ()
{
	float* const qg = qcvm->globals;
	qc::f_pain8 (game::self ());
	QCPP_DONEG ();
}
void f_pain9 ()
{
	float* const qg = qcvm->globals;
	qc::f_pain9 (game::self ());
	QCPP_DONEG ();
}
void fish_pain ()
{
	float* const qg = qcvm->globals;
	qc::fish_pain (Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void monster_fish ()
{
	float* const qg = qcvm->globals;
	qc::monster_fish (game::self ());
	QCPP_DONEG ();
}
} // namespace qct
