// cu_m_shalrath.cpp -- the game code of QuakeC's copper/cu_m_shalrath.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "decls/vr.h"
#include "gview/copper/cu_m_shalrath.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity = 16;
} // namespace fld
namespace qb
{
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_shal_stand = 24230;
constexpr int cu_shal_walk1 = 24231;
constexpr int cu_shal_walk2 = 24232;
constexpr int cu_shal_walk3 = 24233;
constexpr int cu_shal_walk4 = 24234;
constexpr int cu_shal_walk5 = 24235;
constexpr int cu_shal_walk6 = 24236;
constexpr int cu_shal_walk7 = 24237;
constexpr int cu_shal_walk8 = 24238;
constexpr int cu_shal_walk9 = 24239;
constexpr int cu_shal_walk10 = 24240;
constexpr int cu_shal_walk11 = 24241;
constexpr int cu_shal_walk12 = 24242;
constexpr int cu_shal_run1 = 24243;
constexpr int cu_shal_run2 = 24244;
constexpr int cu_shal_run3 = 24245;
constexpr int cu_shal_run4 = 24246;
constexpr int cu_shal_run5 = 24247;
constexpr int cu_shal_run6 = 24248;
constexpr int cu_shal_run7 = 24249;
constexpr int cu_shal_run8 = 24250;
constexpr int cu_shal_run9 = 24251;
constexpr int cu_shal_run10 = 24252;
constexpr int cu_shal_run11 = 24253;
constexpr int cu_shal_run12 = 24254;
constexpr int cu_shal_attack1 = 24255;
constexpr int cu_shal_attack2 = 24256;
constexpr int cu_shal_attack3 = 24257;
constexpr int cu_shal_attack4 = 24258;
constexpr int cu_shal_attack5 = 24259;
constexpr int cu_shal_attack6 = 24260;
constexpr int cu_shal_attack7 = 24261;
constexpr int cu_shal_attack8 = 24262;
constexpr int cu_shal_attack9 = 24263;
constexpr int cu_shal_attack10 = 24264;
constexpr int cu_shal_attack11 = 24265;
constexpr int cu_shal_pain1 = 24266;
constexpr int cu_shal_pain2 = 24267;
constexpr int cu_shal_pain3 = 24268;
constexpr int cu_shal_pain4 = 24269;
constexpr int cu_shal_pain5 = 24270;
constexpr int cu_shal_death1 = 24271;
constexpr int cu_shal_death2 = 24272;
constexpr int cu_shal_death3 = 24273;
constexpr int cu_shal_death4 = 24274;
constexpr int cu_shal_death5 = 24275;
constexpr int cu_shal_death6 = 24276;
constexpr int cu_shal_death7 = 24277;
constexpr int cu_shalrath_pain = 24278;
constexpr int cu_shalrath_die = 24279;
constexpr int cu_ShalMissileExplode = 24280;
constexpr int cu_ShalMissileTouch = 24281;
constexpr int cu_ShalTurnToward = 24282;
constexpr int cu_ShalHome = 24283;
constexpr int cu_ShalMissile = 24284;
constexpr int cu_monster_shalrath_spawn = 24285;
constexpr int cu_monster_shalrath_spawner = 24286;
constexpr int cu_monster_shalrath = 24287;
} // namespace fnum
// the string immediates, named (GAME_CPP_IDIOMS.md step 8: Misc/quakevr/game_strs.py)
namespace qstr
{
constexpr game::StrImm monster_shalrath {53653}; // "monster_shalrath"
constexpr game::StrImm progs_h_shal_mdl {53715}; // "progs/h_shal.mdl"
constexpr game::StrImm progs_shalrath_mdl {55477}; // "progs/shalrath.mdl"
constexpr game::StrImm progs_v_spike2_mdl {76132}; // "progs/v_spike2.mdl"
constexpr game::StrImm progs_v_spike_mdl {55604}; // "progs/v_spike.mdl"
constexpr game::StrImm shalrath_attack2_wav {55606}; // "shalrath/attack2.wav"
constexpr game::StrImm shalrath_attack_wav {55605}; // "shalrath/attack.wav"
constexpr game::StrImm shalrath_death_wav {55607}; // "shalrath/death.wav"
constexpr game::StrImm shalrath_idle_wav {55608}; // "shalrath/idle.wav"
constexpr game::StrImm shalrath_pain_wav {55609}; // "shalrath/pain.wav"
constexpr game::StrImm shalrath_sight_wav {53654}; // "shalrath/sight.wav"
constexpr game::StrImm voreball {76133}; // "voreball"
constexpr game::StrImm was_exploded_by_a_vore {76134}; // "was exploded by a Vore"
constexpr game::StrImm zombie {55627}; // "zombie"
} // namespace qstr
using game::Ent;
using game::FnFrame;
namespace bi = game::bi;
using game::Str;
} // namespace

namespace qc
{

// copper/cu_m_shalrath.qc:34
void cu_shal_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_stand);
	// void() cu_shal_stand     =[      $walk1,       cu_shal_stand    ] {cu_ai_stand();}
	game::self ().state (23.0f, G->cu_shal_stand);
	qc::cu_ai_stand ();
}

// copper/cu_m_shalrath.qc:36
void cu_shal_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk1);
	bool t0;
	// void() cu_shal_walk1     =[      $walk2,       cu_shal_walk2    ] {
	game::self ().state (24.0f, G->cu_shal_walk2);
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "shalrath/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shalrath_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_walk(6);}
	qc::cu_ai_walk (6.0f);
}

// copper/cu_m_shalrath.qc:40
void cu_shal_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk2);
	// void() cu_shal_walk2     =[      $walk3,       cu_shal_walk3    ] {cu_ai_walk(4);}
	game::self ().state (25.0f, G->cu_shal_walk3);
	qc::cu_ai_walk (4.0f);
}

// copper/cu_m_shalrath.qc:41
void cu_shal_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk3);
	// void() cu_shal_walk3     =[      $walk4,       cu_shal_walk4    ] {cu_ai_walk(0);}
	game::self ().state (26.0f, G->cu_shal_walk4);
	qc::cu_ai_walk (0.0f);
}

// copper/cu_m_shalrath.qc:42
void cu_shal_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk4);
	// void() cu_shal_walk4     =[      $walk5,       cu_shal_walk5    ] {cu_ai_walk(0);}
	game::self ().state (27.0f, G->cu_shal_walk5);
	qc::cu_ai_walk (0.0f);
}

// copper/cu_m_shalrath.qc:43
void cu_shal_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk5);
	// void() cu_shal_walk5     =[      $walk6,       cu_shal_walk6    ] {cu_ai_walk(0);}
	game::self ().state (28.0f, G->cu_shal_walk6);
	qc::cu_ai_walk (0.0f);
}

// copper/cu_m_shalrath.qc:44
void cu_shal_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk6);
	// void() cu_shal_walk6     =[      $walk7,       cu_shal_walk7    ] {cu_ai_walk(0);}
	game::self ().state (29.0f, G->cu_shal_walk7);
	qc::cu_ai_walk (0.0f);
}

// copper/cu_m_shalrath.qc:45
void cu_shal_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk7);
	// void() cu_shal_walk7     =[      $walk8,       cu_shal_walk8    ] {cu_ai_walk(5);}
	game::self ().state (30.0f, G->cu_shal_walk8);
	qc::cu_ai_walk (5.0f);
}

// copper/cu_m_shalrath.qc:46
void cu_shal_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk8);
	// void() cu_shal_walk8     =[      $walk9,       cu_shal_walk9    ] {cu_ai_walk(6);}
	game::self ().state (31.0f, G->cu_shal_walk9);
	qc::cu_ai_walk (6.0f);
}

// copper/cu_m_shalrath.qc:47
void cu_shal_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk9);
	// void() cu_shal_walk9     =[      $walk10,       cu_shal_walk10    ] {cu_ai_walk(5);}
	game::self ().state (32.0f, G->cu_shal_walk10);
	qc::cu_ai_walk (5.0f);
}

// copper/cu_m_shalrath.qc:48
void cu_shal_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk10);
	// void() cu_shal_walk10    =[      $walk11,       cu_shal_walk11    ] {cu_ai_walk(0);}
	game::self ().state (33.0f, G->cu_shal_walk11);
	qc::cu_ai_walk (0.0f);
}

// copper/cu_m_shalrath.qc:49
void cu_shal_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk11);
	// void() cu_shal_walk11    =[      $walk12,       cu_shal_walk12    ] {cu_ai_walk(4);}
	game::self ().state (34.0f, G->cu_shal_walk12);
	qc::cu_ai_walk (4.0f);
}

// copper/cu_m_shalrath.qc:50
void cu_shal_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_walk12);
	// void() cu_shal_walk12    =[      $walk1,       cu_shal_walk1    ] {cu_ai_walk(5);}
	game::self ().state (23.0f, G->cu_shal_walk1);
	qc::cu_ai_walk (5.0f);
}

// copper/cu_m_shalrath.qc:52
void cu_shal_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run1);
	// void() cu_shal_run1     =[      $walk2,       cu_shal_run2    ] {cu_ai_run(6);}
	game::self ().state (24.0f, G->cu_shal_run2);
	qc::cu_ai_run (6.0f);
}

// copper/cu_m_shalrath.qc:53
void cu_shal_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run2);
	// void() cu_shal_run2     =[      $walk3,       cu_shal_run3    ] {cu_ai_run(4);}
	game::self ().state (25.0f, G->cu_shal_run3);
	qc::cu_ai_run (4.0f);
}

// copper/cu_m_shalrath.qc:54
void cu_shal_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run3);
	// void() cu_shal_run3     =[      $walk4,       cu_shal_run4    ] {cu_ai_run(0);}
	game::self ().state (26.0f, G->cu_shal_run4);
	qc::cu_ai_run (0.0f);
}

// copper/cu_m_shalrath.qc:55
void cu_shal_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run4);
	// void() cu_shal_run4     =[      $walk5,       cu_shal_run5    ] {cu_ai_run(0);}
	game::self ().state (27.0f, G->cu_shal_run5);
	qc::cu_ai_run (0.0f);
}

// copper/cu_m_shalrath.qc:56
void cu_shal_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run5);
	// void() cu_shal_run5     =[      $walk6,       cu_shal_run6    ] {cu_ai_run(0);}
	game::self ().state (28.0f, G->cu_shal_run6);
	qc::cu_ai_run (0.0f);
}

// copper/cu_m_shalrath.qc:57
void cu_shal_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run6);
	// void() cu_shal_run6     =[      $walk7,       cu_shal_run7    ] {cu_ai_run(0);}
	game::self ().state (29.0f, G->cu_shal_run7);
	qc::cu_ai_run (0.0f);
}

// copper/cu_m_shalrath.qc:58
void cu_shal_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run7);
	// void() cu_shal_run7     =[      $walk8,       cu_shal_run8    ] {cu_ai_run(5);}
	game::self ().state (30.0f, G->cu_shal_run8);
	qc::cu_ai_run (5.0f);
}

// copper/cu_m_shalrath.qc:59
void cu_shal_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run8);
	// void() cu_shal_run8     =[      $walk9,       cu_shal_run9    ] {cu_ai_run(6);}
	game::self ().state (31.0f, G->cu_shal_run9);
	qc::cu_ai_run (6.0f);
}

// copper/cu_m_shalrath.qc:60
void cu_shal_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run9);
	// void() cu_shal_run9     =[      $walk10,       cu_shal_run10    ] {cu_ai_run(5);}
	game::self ().state (32.0f, G->cu_shal_run10);
	qc::cu_ai_run (5.0f);
}

// copper/cu_m_shalrath.qc:61
void cu_shal_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run10);
	// void() cu_shal_run10    =[      $walk11,       cu_shal_run11    ] {cu_ai_run(0);}
	game::self ().state (33.0f, G->cu_shal_run11);
	qc::cu_ai_run (0.0f);
}

// copper/cu_m_shalrath.qc:62
void cu_shal_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run11);
	// void() cu_shal_run11    =[      $walk12,       cu_shal_run12    ] {cu_ai_run(4);}
	game::self ().state (34.0f, G->cu_shal_run12);
	qc::cu_ai_run (4.0f);
}

// copper/cu_m_shalrath.qc:63
void cu_shal_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_run12);
	bool t0;
	// void() cu_shal_run12    =[      $walk1,       cu_shal_run1    ] {cu_ai_run(5);
	game::self ().state (23.0f, G->cu_shal_run1);
	qc::cu_ai_run (5.0f);
	// if (random() < 0.2)
	t0 = qbi::random () < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "shalrath/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound (G->self, G->VR_ATT_DAGGER_, qstr::shalrath_idle_wav, 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_shalrath.qc:68
void cu_shal_attack1 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack1);
	// void() cu_shal_attack1     =[      $attack1,       cu_shal_attack2    ] {
	self.state (0.0f, G->cu_shal_attack2);
	// sound (self, cu_CHAN_VOICE, "shalrath/attack.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shalrath_attack_wav, 1.0f, G->TRUE_);
	// cu_ai_face();
	qc::cu_ai_face (self);
	// }
}

// copper/cu_m_shalrath.qc:72
void cu_shal_attack2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack2);
	// void() cu_shal_attack2     =[      $attack2,       cu_shal_attack3    ] {cu_ai_face();}
	self.state (1.0f, G->cu_shal_attack3);
	qc::cu_ai_face (self);
}

// copper/cu_m_shalrath.qc:73
void cu_shal_attack3 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack3);
	// void() cu_shal_attack3     =[      $attack3,       cu_shal_attack4    ] {cu_ai_face();}
	self.state (2.0f, G->cu_shal_attack4);
	qc::cu_ai_face (self);
}

// copper/cu_m_shalrath.qc:74
void cu_shal_attack4 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack4);
	// void() cu_shal_attack4     =[      $attack4,       cu_shal_attack5    ] {cu_ai_face();}
	self.state (3.0f, G->cu_shal_attack5);
	qc::cu_ai_face (self);
}

// copper/cu_m_shalrath.qc:75
void cu_shal_attack5 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack5);
	// void() cu_shal_attack5     =[      $attack5,       cu_shal_attack6    ] {cu_ai_face();}
	self.state (4.0f, G->cu_shal_attack6);
	qc::cu_ai_face (self);
}

// copper/cu_m_shalrath.qc:76
void cu_shal_attack6 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack6);
	// void() cu_shal_attack6     =[      $attack6,       cu_shal_attack7    ] {cu_ai_face();}
	self.state (5.0f, G->cu_shal_attack7);
	qc::cu_ai_face (self);
}

// copper/cu_m_shalrath.qc:77
void cu_shal_attack7 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack7);
	// void() cu_shal_attack7     =[      $attack7,       cu_shal_attack8    ] {
	self.state (6.0f, G->cu_shal_attack8);
	// cu_ai_face();
	qc::cu_ai_face (self);
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// self.dest = cu_enemy_vispos();
		self.set (&qfields::dest, qc::cu_enemy_vispos (self));
	}
	// }
}

// copper/cu_m_shalrath.qc:82
void cu_shal_attack8 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack8);
	float t0;
	// void() cu_shal_attack8     =[      $attack8,       cu_shal_attack9    ] {
	self.state (7.0f, G->cu_shal_attack9);
	// cu_ai_face();
	qc::cu_ai_face (self);
	// if (cu_skill == 3 && cu_visible(self.enemy))
	t0 = G->cu_skill == 3.0f;
	if (QI (t0))
	{
		F (OFS_RETURN) = qc::cu_visible (self, self->enemy);
	}
	if (t0 && F (OFS_RETURN))
	{
		// self.dest = cu_enemy_vispos();
		self.set (&qfields::dest, qc::cu_enemy_vispos (self));
	}
	// }
}

// copper/cu_m_shalrath.qc:87
void cu_shal_attack9 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack9);
	// void() cu_shal_attack9     =[      $attack9,       cu_shal_attack10   ] {cu_ShalMissile();}
	self.state (8.0f, G->cu_shal_attack10);
	qc::cu_ShalMissile (self);
}

// copper/cu_m_shalrath.qc:88
void cu_shal_attack10 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack10);
	// void() cu_shal_attack10    =[      $attack10,      cu_shal_attack11   ] {cu_ai_face();}
	self.state (9.0f, G->cu_shal_attack11);
	qc::cu_ai_face (self);
}

// copper/cu_m_shalrath.qc:89
void cu_shal_attack11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_attack11);
	// void() cu_shal_attack11    =[      $attack11,      cu_shal_run1   ] {}
	game::self ().state (10.0f, G->cu_shal_run1);
}

// copper/cu_m_shalrath.qc:91
void cu_shal_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_pain1);
	// void() cu_shal_pain1       =[      $pain1, cu_shal_pain2      ] {}
	game::self ().state (11.0f, G->cu_shal_pain2);
}

// copper/cu_m_shalrath.qc:92
void cu_shal_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_pain2);
	// void() cu_shal_pain2       =[      $pain2, cu_shal_pain3      ] {}
	game::self ().state (12.0f, G->cu_shal_pain3);
}

// copper/cu_m_shalrath.qc:93
void cu_shal_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_pain3);
	// void() cu_shal_pain3       =[      $pain3, cu_shal_pain4      ] {}
	game::self ().state (13.0f, G->cu_shal_pain4);
}

// copper/cu_m_shalrath.qc:94
void cu_shal_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_pain4);
	// void() cu_shal_pain4       =[      $pain4, cu_shal_pain5      ] {}
	game::self ().state (14.0f, G->cu_shal_pain5);
}

// copper/cu_m_shalrath.qc:95
void cu_shal_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_pain5);
	// void() cu_shal_pain5       =[      $pain5, cu_shal_run1      ] {}
	game::self ().state (15.0f, G->cu_shal_run1);
}

// copper/cu_m_shalrath.qc:97
void cu_shal_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_death1);
	// void() cu_shal_death1      =[      $death1,        cu_shal_death2     ] {}
	game::self ().state (16.0f, G->cu_shal_death2);
}

// copper/cu_m_shalrath.qc:98
void cu_shal_death2 (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_death2);
	// void() cu_shal_death2      =[      $death2,        cu_shal_death3     ] {self.solid = cu_SOLID_NOT;}
	self.state (17.0f, G->cu_shal_death3);
	self.set (&qfields::solid, 0.0f);
}

// copper/cu_m_shalrath.qc:99
void cu_shal_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_death3);
	// void() cu_shal_death3      =[      $death3,        cu_shal_death4     ] {}
	game::self ().state (18.0f, G->cu_shal_death4);
}

// copper/cu_m_shalrath.qc:100
void cu_shal_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_death4);
	// void() cu_shal_death4      =[      $death4,        cu_shal_death5     ] {}
	game::self ().state (19.0f, G->cu_shal_death5);
}

// copper/cu_m_shalrath.qc:101
void cu_shal_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_death5);
	// void() cu_shal_death5      =[      $death5,        cu_shal_death6     ] {}
	game::self ().state (20.0f, G->cu_shal_death6);
}

// copper/cu_m_shalrath.qc:102
void cu_shal_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_death6);
	// void() cu_shal_death6      =[      $death6,        cu_shal_death7     ] {}
	game::self ().state (21.0f, G->cu_shal_death7);
}

// copper/cu_m_shalrath.qc:103
void cu_shal_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shal_death7);
	// void() cu_shal_death7      =[      $death7,        cu_SUB_Null    ] {}
	game::self ().state (22.0f, G->cu_SUB_Null);
}

// copper/cu_m_shalrath.qc:107
void cu_shalrath_pain (Ent self, Ent, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shalrath_pain);
	// if (self.health <= 0) return;
	if (self->health <= 0.0f)
	{
		return;
	}
	// if (self.cu_pain_finished > time) return;
	if (self->cu_pain_finished > G->time)
	{
		return;
	}
	// sound (self, cu_CHAN_VOICE, "shalrath/pain.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shalrath_pain_wav, 1.0f, G->TRUE_);
	// cu_shal_pain1();
	qc::cu_shal_pain1 ();
	// cu_PainFinished(3);
	qc::cu_PainFinished (self, 3.0f);
	// }
}

// copper/cu_m_shalrath.qc:118
void cu_shalrath_die (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_shalrath_die);
	// if (self.health < -90)
	if (self->health < -90.0f)
	{
		// cu_Gib ("progs/h_shal.mdl", self.health);
		qc::cu_Gib (self, qstr::progs_h_shal_mdl, self->health);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "shalrath/death.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->VR_ATT_DAGGER_, qstr::shalrath_death_wav, 1.0f, G->TRUE_);
	// cu_shal_death1();
	qc::cu_shal_death1 ();
	// }
}

// copper/cu_m_shalrath.qc:137
void cu_ShalMissileExplode ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ShalMissileExplode);
	// cu_T_RadiusDamage (self, self.cu_trueowner, 40, world, cu_DMGTYPE_EXPLOSION); // QVR: the parameter's default, explicit
	F (OFS_PARM1) = E (G->self)->cu_trueowner.bits ();
	I (OFS_PARM0) = G->self.ofs ();
	F (OFS_PARM2) = 40.0f;
	I (OFS_PARM3) = G->world.ofs ();
	F (OFS_PARM4) = G->TRUE_;
	QCPP_CALL (825424, 5, qct::cu_T_RadiusDamage);
	// cu_T_ExplosiveTouch();
	qc::cu_T_ExplosiveTouch ();
	// }
}

// copper/cu_m_shalrath.qc:145
void cu_ShalMissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ShalMissileTouch);
	float t0;
	// if (cu_CheckProjectilePassthru()) return;
	t0 = qc::cu_CheckProjectilePassthru (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (other == self.owner)
	if (G->other == E (G->self)->owner)
	{
		// return;  // don't explode on owner
		return;
	}
	// if (other.cu_type == "zombie")
	if (QCPP_SEQ (E (G->other)->cu_type, qstr::zombie))
	{
		// cu_T_Damage (other, self, self.cu_trueowner, other.health + 25);
		qc::cu_T_Damage (G->other, G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), E (G->other)->health + 25.0f, 0.0f);
		// else if (other.cu_type == "zombie")
	}
	else if (QCPP_SEQ (E (G->other)->cu_type, qstr::zombie))
	{
		// cu_T_Damage (other, self, self.cu_trueowner, 24);
		qc::cu_T_Damage (G->other, G->self, Ent (QI (E (G->self)->cu_trueowner.bits ())), 24.0f, 0.0f);
	}
	// cu_ShalMissileExplode();
	qc::cu_ShalMissileExplode ();
	// }
}

// copper/cu_m_shalrath.qc:159
glm::vec3 cu_ShalTurnToward (Ent self, glm::vec3 cu_targ, float cu_turnrate)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ShalTurnToward);
	float t1;
	glm::vec3 cu_vel, cu_aimdir, cu_temp, cu_temp2, cu_out;
	// cu_temp = cu_targ + '0 0 10';
	cu_temp = cu_targ + glm::vec3 (0.0f, 0.0f, 10.0f);
	// cu_aimdir = cu_temp - self.origin;
	cu_aimdir = cu_temp - self->origin;
	// cu_aimdir = normalize(cu_aimdir);
	cu_aimdir = qbi::normalize (cu_aimdir);
	// cu_vel = normalize(self.velocity);
	cu_vel = qbi::normalize (self->velocity);
	// cu_temp = cu_CrossProduct(cu_vel, cu_aimdir);
	cu_temp = qc::cu_CrossProduct (cu_vel, cu_aimdir);
	// if (fabs(cu_temp_z) > 0.92)
	t1 = qbi::fabs (cu_temp.z) > 0.920000017f;
	if (QI (t1))
	{
		// cu_temp_z *= 4;
		cu_temp.z = cu_temp.z * 4.0f;
		// cu_temp = normalize(cu_temp);
		cu_temp = qbi::normalize (cu_temp);
	}
	// cu_out = cu_rotateVectorAround(cu_vel, cu_temp, cu_turnrate * cu_SHAL_BALL_THINK_RATE);
	cu_out = qc::cu_rotateVectorAround (cu_vel, cu_temp, cu_turnrate * G->VR_MELEE_RELOAD_FROM_);
	// cu_temp2 = cu_CrossProduct(cu_out, cu_aimdir);
	cu_temp2 = qc::cu_CrossProduct (cu_out, cu_aimdir);
	// if ((cu_temp * cu_temp2) < 0)
	if (qdot (cu_temp, cu_temp2) < 0.0f)
	{
		// return cu_aimdir;
		return cu_aimdir;
	}
	// return cu_out;
	return cu_out;
}

// copper/cu_m_shalrath.qc:185
void cu_ShalHome ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ShalHome);
	float cu_dist, cu_rate, cu_dot, t0;
	int t1 = I (77503); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.cu_lifetime_finished < time)
	if (E (G->self)->cu_lifetime_finished < G->time)
	{
		// cu_ShalMissileExplode();
		qc::cu_ShalMissileExplode ();
		// return;
		return;
	}
	// if (!cu_alive(self.enemy))
	t0 = qc::cu_alive (Ent (QI (E (G->self)->enemy.bits ())));
	if (!QI (t0))
	{
		// self.think = cu_ShalMissileExplode;
		game::self ().set (&qfields::think, G->cu_ShalMissileExplode);
		// self.nextthink = self.cu_lifetime_finished;
		game::self ().set (&qfields::nextthink, E (G->self)->cu_lifetime_finished);
		// return;
		return;
	}
	// if (!self.deadflag)
	if (!QI (E (G->self)->deadflag))
	{
		// if ( self.owner.health <= 0  // if our mama dies
		t0 = E (E (G->self)->owner)->health <= 0.0f;
		// || self.owner.cu_customflags & cu_CFL_PLUNGE ) // or falls in a hole
		if (!QI (t0))
		{
			t1 = QI ((float)((int)E (E (G->self)->owner)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		}
		if (t0 || QF (t1))
		{
			// self.deadflag = cu_TRUE;
			game::self ().set (&qfields::deadflag, G->TRUE_);
			// setmodel(self, VR_ModelOr("progs/v_spike2.mdl", "progs/v_spike.mdl")); // stop sparkling
			I (OFS_RETURN) = qc::VR_ModelOr (qstr::progs_v_spike2_mdl, qstr::progs_v_spike_mdl).id ();
			bi::setmodel (G->self, Str (QI (F (OFS_RETURN))));
			// setsize(self, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
			bi::setsize (G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		}
		// self.think = cu_ShalHome;
	}
	game::self ().set (&qfields::think, G->cu_ShalHome);
	// self.nextthink = time + cu_SHAL_BALL_THINK_RATE;
	game::self ().set (&qfields::nextthink, G->time + G->VR_MELEE_RELOAD_FROM_);
	// cu_rate = cu_SHAL_BALL_TURN_RATE;
	cu_rate = G->cu_SHAL_BALL_TURN_RATE;
	// cu_dot = normalize(self.velocity) * normalize(self.enemy.origin - self.origin);
	QSETV (OFS_RETURN, qbi::normalize (E (G->self)->velocity));
	QSETV (OFS_PARM0, E (E (G->self)->enemy)->origin - E (G->self)->origin);
	v0 = QV (OFS_RETURN);
	QCPP_BUILTIN (825545, 1, 8); // normalize
	cu_dot = qdot (v0, QV (OFS_RETURN));
	// self.owner = self.cu_trueowner;
	game::self ().set (&qfields::owner, E (G->self)->cu_trueowner);
	// cu_dist = vlen(self.enemy.origin - self.origin);
	cu_dist = qbi::vlen (E (E (G->self)->enemy)->origin - E (G->self)->origin);
	// cu_dist = cu_saturate( (cu_dist-200) / 600 );
	cu_dist = qc::cu_saturate ((cu_dist + -200.0f) / 600.0f);
	// if (cu_skill < 3)
	if (G->cu_skill < 3.0f)
	{
		// || cu_has_invis(self.enemy)   // if target is invis
		t0 = E (G->self)->deadflag;
		t1 = QI (t0 != 0.0f);
		if (!t1)
		{
			F (OFS_RETURN) = qc::cu_has_invis (Ent (QI (E (G->self)->enemy.bits ())));
		}
		t0 = t0 || F (OFS_RETURN);
		// || pointcontents(self.origin) < cu_CONTENT_SOLID ) // if voreball is underwater
		if (!QI (t0))
		{
			t1 = QI (bi::pointcontents (E (G->self)->origin) < G->CONTENT_SOLID_);
		}
		if (t0 || QF (t1))
		{
			// if (cu_dot > 0)
			if (cu_dot > 0.0f)
			{
				// cu_rate *= cu_max(1, 1.5 * (1 - cu_dot));
				cu_rate = cu_rate * qc::cu_max (1.0f, 1.5f * (1.0f - cu_dot));
			}
			// self.velocity = cu_SHAL_BALL_VEL * cu_ShalTurnToward(self.enemy.origin, cu_rate * 0.33);
			QSETV (OFS_RETURN,
			       qc::cu_ShalTurnToward (game::self (), E (E (G->self)->enemy)->origin, cu_rate * 0.330000013f));
			QSETV3 (G->self, fld::velocity, 825588, G->VR_GRENSHOT_KNOCK_MIN_ * QV (OFS_RETURN));
			// else // good homing (full turn rate):
			// if (cu_dot < 0)
		}
		else
		{
			if (cu_dot < 0.0f)
			{
				// cu_rate *= cu_min(1.4, 1.4 + fabs(cu_dot));
				t0 = 1.39999998f + qbi::fabs (cu_dot);
				cu_rate = cu_rate * qc::cu_min (1.39999998f, t0);
			}
			// self.velocity = cu_SHAL_BALL_VEL * cu_ShalTurnToward(self.enemy.origin, cu_rate);
			QSETV (OFS_RETURN, qc::cu_ShalTurnToward (game::self (), E (E (G->self)->enemy)->origin, cu_rate));
			QSETV3 (G->self, fld::velocity, 825605, G->VR_GRENSHOT_KNOCK_MIN_ * QV (OFS_RETURN));
			// self.velocity *= 1 + cu_dist;
		}
		v0 = E (G->self)->velocity * (1.0f + cu_dist);
		game::self ().set (&qfields::velocity, v0);
		// self.velocity += cu_Vector(cu_crandom(),cu_crandom(),cu_crandom()) * 16;
		t0 = qc::cu_crandom ();
		t1 = QI (qc::cu_crandom ());
		F (OFS_RETURN) = qc::cu_crandom ();
		v0 = qc::cu_Vector (t0, QF (t1), F (OFS_RETURN)) * 16.0f;
		game::self ().set (&qfields::velocity, E (G->self)->velocity + v0);
		// else
		// cu_enemy_vis = cu_visible(self.enemy);
	}
	else
	{
		G->cu_enemy_vis = qc::cu_visible (game::self (), Ent (QI (E (G->self)->enemy.bits ())));
		// self.cu_dest2 = self.dest;
		game::self ().set (&qfields::cu_dest2, E (G->self)->dest);
		// if (cu_enemy_vis) // go straight to follow player around corners
		if (G->cu_enemy_vis != 0.0f)
		{
			// self.dest = self.enemy.origin;
			v0 = E (E (G->self)->enemy)->origin;
			game::self ().set (&qfields::dest, v0);
			// else if (self.cu_dest2 == self.dest)
		}
		else if (qveq (E (G->self)->cu_dest2, E (G->self)->dest))
		{
			// self.cu_oldvelocity = self.velocity;
			game::self ().set (&qfields::cu_oldvelocity, E (G->self)->velocity);
			// return;
			return;
		}
		// || pointcontents(self.origin) < cu_CONTENT_SOLID )
		t0 = E (G->self)->deadflag;
		t1 = QI (t0 != 0.0f);
		if (!t1)
		{
			t1 = QI (bi::pointcontents (E (G->self)->origin) < G->CONTENT_SOLID_);
		}
		if (t0 || QF (t1))
		{
			// if (cu_dot > 0)
			if (cu_dot > 0.0f)
			{
				// cu_rate *= cu_max(1, 1.5 * (1 - cu_dot));
				cu_rate = cu_rate * qc::cu_max (1.0f, 1.5f * (1.0f - cu_dot));
			}
			// self.velocity = cu_SHAL_BALL_VEL * cu_ShalTurnToward(self.cu_dest2, cu_rate * 0.5);
			QSETV (OFS_RETURN, qc::cu_ShalTurnToward (game::self (), E (G->self)->cu_dest2, cu_rate * 0.5f));
			QSETV3 (G->self, fld::velocity, 825669, G->VR_GRENSHOT_KNOCK_MIN_ * QV (OFS_RETURN));
			// else // evile homing
			// self.velocity = cu_SHAL_BALL_VEL * normalize(self.cu_dest2 + '0 0 10' - self.origin);
		}
		else
		{
			QSETV (OFS_RETURN,
			       qbi::normalize ((E (G->self)->cu_dest2 + glm::vec3 (0.0f, 0.0f, 10.0f)) - E (G->self)->origin));
			QSETV3 (G->self, fld::velocity, 825678, G->VR_GRENSHOT_KNOCK_MIN_ * QV (OFS_RETURN));
			// self.velocity *= 1 + cu_dist;
		}
		v0 = E (G->self)->velocity * (1.0f + cu_dist);
		game::self ().set (&qfields::velocity, v0);
		// self.velocity += cu_Vector(cu_crandom(),cu_crandom(),cu_crandom()) * 16;
		t0 = qc::cu_crandom ();
		t1 = QI (qc::cu_crandom ());
		F (OFS_RETURN) = qc::cu_crandom ();
		v0 = qc::cu_Vector (t0, QF (t1), F (OFS_RETURN)) * 16.0f;
		game::self ().set (&qfields::velocity, E (G->self)->velocity + v0);
		// self.cu_oldvelocity = self.velocity;
	}
	game::self ().set (&qfields::cu_oldvelocity, E (G->self)->velocity);
	// }
}

// copper/cu_m_shalrath.qc:307
void cu_ShalMissile (Ent self)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_ShalMissile);
	float t2;
	int cu_missile;
	glm::vec3 cu_dir, v0;
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, cu_CHAN_WEAPON, "shalrath/attack2.wav", 1, cu_ATTN_NORM);
	qc::sound (self, G->TRUE_, qstr::shalrath_attack2_wav, 1.0f, G->TRUE_);
	// makevectors(self.angles);
	bi::makevectors (self->angles);
	// cu_dir = (cu_enemy_vispos() + '0 0 10') - self.origin + cu_enemy_aim_vertical();
	v0 = qc::cu_enemy_vispos (self) + glm::vec3 (0.0f, 0.0f, 10.0f);
	v0 = v0 - self->origin;
	cu_dir = v0 + qc::cu_enemy_aim_vertical (self);
	// cu_dir = normalize(cu_dir);
	cu_dir = qbi::normalize (cu_dir);
	// if (cu_angledif(self.ideal_yaw, self.angles_y) > 80)
	t2 = qc::cu_angledif (self->ideal_yaw, self->angles.y) > 80.0f;
	if (QI (t2))
	{
		// cu_dir_x = v_forward_x;
		cu_dir.x = G->v_forward.x;
		// cu_dir_y = v_forward_y;
		cu_dir.y = G->v_forward.y;
		// cu_dir = normalize(cu_dir);
		cu_dir = qbi::normalize (cu_dir);
	}
	// cu_missile = cu_launch_projectile(self.origin + '0 0 10' + v_forward * 16, cu_dir * cu_SHAL_BALL_VEL, "voreball");
	v0 = (self->origin + glm::vec3 (0.0f, 0.0f, 10.0f)) + (G->v_forward * 16.0f);
	cu_missile = qc::cu_launch_projectile (self, v0, cu_dir * G->VR_GRENSHOT_KNOCK_MIN_, qstr::voreball).ofs ();
	// cu_SUB_ChangeModel (cu_missile, "progs/v_spike.mdl");
	qc::cu_SUB_ChangeModel (Ent (cu_missile), qstr::progs_v_spike_mdl);
	// cu_missile.avelocity = '300 300 300';
	Ent (cu_missile).set (&qfields::avelocity, glm::vec3 (300.0f, 300.0f, 300.0f));
	// cu_missile.nextthink = time + 0.1;
	Ent (cu_missile).set (&qfields::nextthink, G->time + 0.100000001f);
	// cu_missile.think = cu_ShalHome;
	Ent (cu_missile).set (&qfields::think, G->cu_ShalHome);
	// cu_missile.enemy = self.enemy;
	Ent (cu_missile).set (&qfields::enemy, self->enemy);
	// cu_missile.touch = cu_ShalMissileTouch;
	Ent (cu_missile).set (&qfields::touch, G->cu_ShalMissileTouch);
	// cu_missile.cu_lifetime_finished = time + 30;  // blow up after a while
	Ent (cu_missile).set (&qfields::cu_lifetime_finished, G->time + 30.0f);
	// if (cu_skill == 3) cu_missile.dest = self.dest;
	if (G->cu_skill == 3.0f)
	{
		Ent (cu_missile).set (&qfields::dest, self->dest);
	}
	// }
}

// copper/cu_m_shalrath.qc:341
void cu_monster_shalrath_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_shalrath_spawn);
	// self.classname = "monster_shalrath";
	game::self ().set (&qfields::classname, qstr::monster_shalrath);
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/shalrath.mdl");
	bi::setmodel (G->self, qstr::progs_shalrath_mdl);
	// setsize (self, cu_VEC_HULL2_MIN, cu_VEC_HULL2_MAX);
	bi::setsize (G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// self.health = 400;
	game::self ().set (&qfields::health, 400.0f);
	// self.cu_th_stand = cu_shal_stand;
	game::self ().set (&qfields::cu_th_stand, G->cu_shal_stand);
	// self.cu_th_walk = cu_shal_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_shal_walk1);
	// self.cu_th_run = cu_shal_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_shal_run1);
	// self.cu_th_die = cu_shalrath_die;
	game::self ().set (&qfields::cu_th_die, G->cu_shalrath_die);
	// self.cu_th_pain = cu_shalrath_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_shalrath_pain);
	// self.cu_th_missile = cu_shal_attack1;
	game::self ().set (&qfields::cu_th_missile, G->cu_shal_attack1);
	// self.cu_th_checkattack = cu_CheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_CheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ (E (G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was exploded by a Vore";
		game::self ().set (&qfields::deathtype, qstr::was_exploded_by_a_vore);
	}
	// cu_walkmonster_start();
	qc::cu_walkmonster_start ();
	// }
}

// copper/cu_m_shalrath.qc:368
void cu_monster_shalrath_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_shalrath_spawner);
	// void() cu_monster_shalrath_spawner = {cu_mon_spawner_use(cu_monster_shalrath_spawn);}
	qc::cu_mon_spawner_use (G->cu_monster_shalrath_spawn);
}

/*cu:QUAKED monster_shalrath (1 0 0) (-32 -32 -24) (32 32 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Vore (Shalrath), 400 health points.

Flags:
"ambush" only wake up on seeing the player, not another monster getting angry

"Triggered"	will not spawn until triggered - triggering again will wake him up. Set 'count' to make this a multi-use spawner.
"NoTfog" 	supress teleport glitter when spawned with 'triggered'
"NoTelefrag" will silently fail to spawn if doing so would telefrag an existing monster. will try again automatically 2x/second until it succeeds.
"Instawake" spawn angry at activator

Keys:
"target" entity to trigger when killed
"targetname" entity name
"movedir" set to a velocity to make the monster jump on awakening
*/
// copper/cu_m_shalrath.qc:391
void cu_monster_shalrath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_shalrath);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn (game::self ());
	if (!QI (t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster (game::self ()) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		bi::remove (G->self);
		// return;
		return;
	}
	// precache_model2 ("progs/shalrath.mdl");
	bi::precache_model2 (qstr::progs_shalrath_mdl);
	// precache_model2 ("progs/h_shal.mdl");
	bi::precache_model2 (qstr::progs_h_shal_mdl);
	// precache_model2 ("progs/v_spike.mdl");
	bi::precache_model2 (qstr::progs_v_spike_mdl);
	// precache_model2 (VR_ModelOr("progs/v_spike2.mdl", "progs/v_spike.mdl"));
	bi::precache_model2 (Str (QI (qc::VR_ModelOr (qstr::progs_v_spike2_mdl, qstr::progs_v_spike_mdl).bits ())));
	// precache_sound2 ("shalrath/attack.wav");
	bi::precache_sound2 (qstr::shalrath_attack_wav);
	// precache_sound2 ("shalrath/attack2.wav");
	bi::precache_sound2 (qstr::shalrath_attack2_wav);
	// precache_sound2 ("shalrath/death.wav");
	bi::precache_sound2 (qstr::shalrath_death_wav);
	// precache_sound2 ("shalrath/idle.wav");
	bi::precache_sound2 (qstr::shalrath_idle_wav);
	// precache_sound2 ("shalrath/pain.wav");
	bi::precache_sound2 (qstr::shalrath_pain_wav);
	// precache_sound2 ("shalrath/sight.wav");
	bi::precache_sound2 (qstr::shalrath_sight_wav);
	// self.health = 400;
	game::self ().set (&qfields::health, 400.0f);
	// setsize (self, cu_VEC_HULL2_MIN, cu_VEC_HULL2_MAX);
	bi::setsize (G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// if ( cu_monster_spawnsetup( cu_monster_shalrath_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup (game::self (), G->cu_monster_shalrath_spawner) != 0.0f;
	if (QI (t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster (game::self (), 1.0f);
	// cu_monster_shalrath_spawn();
	qc::cu_monster_shalrath_spawn ();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_shal_stand ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_stand ();
	QCPP_DONEG ();
}
void cu_shal_walk1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk1 ();
	QCPP_DONEG ();
}
void cu_shal_walk2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk2 ();
	QCPP_DONEG ();
}
void cu_shal_walk3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk3 ();
	QCPP_DONEG ();
}
void cu_shal_walk4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk4 ();
	QCPP_DONEG ();
}
void cu_shal_walk5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk5 ();
	QCPP_DONEG ();
}
void cu_shal_walk6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk6 ();
	QCPP_DONEG ();
}
void cu_shal_walk7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk7 ();
	QCPP_DONEG ();
}
void cu_shal_walk8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk8 ();
	QCPP_DONEG ();
}
void cu_shal_walk9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk9 ();
	QCPP_DONEG ();
}
void cu_shal_walk10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk10 ();
	QCPP_DONEG ();
}
void cu_shal_walk11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk11 ();
	QCPP_DONEG ();
}
void cu_shal_walk12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_walk12 ();
	QCPP_DONEG ();
}
void cu_shal_run1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run1 ();
	QCPP_DONEG ();
}
void cu_shal_run2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run2 ();
	QCPP_DONEG ();
}
void cu_shal_run3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run3 ();
	QCPP_DONEG ();
}
void cu_shal_run4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run4 ();
	QCPP_DONEG ();
}
void cu_shal_run5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run5 ();
	QCPP_DONEG ();
}
void cu_shal_run6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run6 ();
	QCPP_DONEG ();
}
void cu_shal_run7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run7 ();
	QCPP_DONEG ();
}
void cu_shal_run8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run8 ();
	QCPP_DONEG ();
}
void cu_shal_run9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run9 ();
	QCPP_DONEG ();
}
void cu_shal_run10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run10 ();
	QCPP_DONEG ();
}
void cu_shal_run11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run11 ();
	QCPP_DONEG ();
}
void cu_shal_run12 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_run12 ();
	QCPP_DONEG ();
}
void cu_shal_attack1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack1 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_attack2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack2 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_attack3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack3 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_attack4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack4 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_attack5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack5 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_attack6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack6 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_attack7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack7 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_attack8 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack8 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_attack9 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack9 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_attack10 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack10 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_attack11 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_attack11 ();
	QCPP_DONEG ();
}
void cu_shal_pain1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_pain1 ();
	QCPP_DONEG ();
}
void cu_shal_pain2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_pain2 ();
	QCPP_DONEG ();
}
void cu_shal_pain3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_pain3 ();
	QCPP_DONEG ();
}
void cu_shal_pain4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_pain4 ();
	QCPP_DONEG ();
}
void cu_shal_pain5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_pain5 ();
	QCPP_DONEG ();
}
void cu_shal_death1 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_death1 ();
	QCPP_DONEG ();
}
void cu_shal_death2 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_death2 (game::self ());
	QCPP_DONEG ();
}
void cu_shal_death3 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_death3 ();
	QCPP_DONEG ();
}
void cu_shal_death4 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_death4 ();
	QCPP_DONEG ();
}
void cu_shal_death5 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_death5 ();
	QCPP_DONEG ();
}
void cu_shal_death6 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_death6 ();
	QCPP_DONEG ();
}
void cu_shal_death7 ()
{
	float* const qg = qcvm->globals;
	qc::cu_shal_death7 ();
	QCPP_DONEG ();
}
void cu_shalrath_pain ()
{
	float* const qg = qcvm->globals;
	qc::cu_shalrath_pain (game::self (), Ent (I (OFS_PARM0)), F (OFS_PARM1));
	QCPP_DONEG ();
}
void cu_shalrath_die ()
{
	float* const qg = qcvm->globals;
	qc::cu_shalrath_die (game::self ());
	QCPP_DONEG ();
}
void cu_ShalMissileExplode ()
{
	float* const qg = qcvm->globals;
	qc::cu_ShalMissileExplode ();
	QCPP_DONEG ();
}
void cu_ShalMissileTouch ()
{
	float* const qg = qcvm->globals;
	qc::cu_ShalMissileTouch ();
	QCPP_DONEG ();
}
void cu_ShalTurnToward ()
{
	float* const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_ShalTurnToward (game::self (), QV (OFS_PARM0), F (OFS_PARM1));
	QSETV (OFS_RETURN, r);
}
void cu_ShalHome ()
{
	float* const qg = qcvm->globals;
	qc::cu_ShalHome ();
	QCPP_DONEG ();
}
void cu_ShalMissile ()
{
	float* const qg = qcvm->globals;
	qc::cu_ShalMissile (game::self ());
	QCPP_DONEG ();
}
void cu_monster_shalrath_spawn ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_shalrath_spawn ();
	QCPP_DONEG ();
}
void cu_monster_shalrath_spawner ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_shalrath_spawner ();
	QCPP_DONEG ();
}
void cu_monster_shalrath ()
{
	float* const qg = qcvm->globals;
	qc::cu_monster_shalrath ();
	QCPP_DONEG ();
}
} // namespace qct
