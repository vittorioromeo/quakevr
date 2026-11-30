// cu_m_shalrath.cpp -- the game code of QuakeC's copper/cu_m_shalrath.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m.h"
#include "decls/copper_cu.h"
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
constexpr int dest = 502;
constexpr int solid = 9;
constexpr int think = 44;
constexpr int nextthink = 46;
constexpr int deadflag = 61;
constexpr int owner = 95;
constexpr int velocity = 16;
constexpr int cu_dest2 = 4323;
constexpr int cu_oldvelocity = 4344;
constexpr int effects = 32;
constexpr int avelocity = 22;
constexpr int enemy = 75;
constexpr int touch = 42;
constexpr int cu_lifetime_finished = 4342;
constexpr int classname = 28;
constexpr int health = 48;
constexpr int cu_th_stand = 4281;
constexpr int cu_th_walk = 4282;
constexpr int cu_th_run = 4283;
constexpr int cu_th_die = 4287;
constexpr int cu_th_pain = 4286;
constexpr int cu_th_missile = 4284;
constexpr int cu_th_checkattack = 4288;
constexpr int deathtype = 495;
} // namespace fld
namespace qb
{
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int pointcontents = 36;
constexpr int makevectors = 2;
constexpr int remove = 14;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
} // namespace qb
} // namespace

namespace qc
{

// copper/cu_m_shalrath.qc:34
void cu_shal_stand ()
{
	QCPP_ENTERF(24230, 2);
	// void() cu_shal_stand     =[      $walk1,       cu_shal_stand    ] {cu_ai_stand();}
	QCPP_STATE(23.0f, G->cu_shal_stand);
	QCPP_CALL(825192, 0, qct::cu_ai_stand);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:36
void cu_shal_walk1 ()
{
	QCPP_ENTERF(24231, 2);
	bool t0;
	// void() cu_shal_walk1     =[      $walk2,       cu_shal_walk2    ] {
	QCPP_STATE(24.0f, G->cu_shal_walk2);
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "shalrath/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55608, "shalrath/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_walk(6);}
	qc::cu_ai_walk(6.0f);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:40
void cu_shal_walk2 ()
{
	QCPP_ENTERF(24232, 3);
	// void() cu_shal_walk2     =[      $walk3,       cu_shal_walk3    ] {cu_ai_walk(4);}
	QCPP_STATE(25.0f, G->cu_shal_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(825209, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:41
void cu_shal_walk3 ()
{
	QCPP_ENTERF(24233, 3);
	// void() cu_shal_walk3     =[      $walk4,       cu_shal_walk4    ] {cu_ai_walk(0);}
	QCPP_STATE(26.0f, G->cu_shal_walk4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(825213, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:42
void cu_shal_walk4 ()
{
	QCPP_ENTERF(24234, 3);
	// void() cu_shal_walk4     =[      $walk5,       cu_shal_walk5    ] {cu_ai_walk(0);}
	QCPP_STATE(27.0f, G->cu_shal_walk5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(825217, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:43
void cu_shal_walk5 ()
{
	QCPP_ENTERF(24235, 3);
	// void() cu_shal_walk5     =[      $walk6,       cu_shal_walk6    ] {cu_ai_walk(0);}
	QCPP_STATE(28.0f, G->cu_shal_walk6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(825221, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:44
void cu_shal_walk6 ()
{
	QCPP_ENTERF(24236, 3);
	// void() cu_shal_walk6     =[      $walk7,       cu_shal_walk7    ] {cu_ai_walk(0);}
	QCPP_STATE(29.0f, G->cu_shal_walk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(825225, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:45
void cu_shal_walk7 ()
{
	QCPP_ENTERF(24237, 3);
	// void() cu_shal_walk7     =[      $walk8,       cu_shal_walk8    ] {cu_ai_walk(5);}
	QCPP_STATE(30.0f, G->cu_shal_walk8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(825229, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:46
void cu_shal_walk8 ()
{
	QCPP_ENTERF(24238, 3);
	// void() cu_shal_walk8     =[      $walk9,       cu_shal_walk9    ] {cu_ai_walk(6);}
	QCPP_STATE(31.0f, G->cu_shal_walk9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(825233, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:47
void cu_shal_walk9 ()
{
	QCPP_ENTERF(24239, 3);
	// void() cu_shal_walk9     =[      $walk10,       cu_shal_walk10    ] {cu_ai_walk(5);}
	QCPP_STATE(32.0f, G->cu_shal_walk10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(825237, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:48
void cu_shal_walk10 ()
{
	QCPP_ENTERF(24240, 3);
	// void() cu_shal_walk10    =[      $walk11,       cu_shal_walk11    ] {cu_ai_walk(0);}
	QCPP_STATE(33.0f, G->cu_shal_walk11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(825241, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:49
void cu_shal_walk11 ()
{
	QCPP_ENTERF(24241, 3);
	// void() cu_shal_walk11    =[      $walk12,       cu_shal_walk12    ] {cu_ai_walk(4);}
	QCPP_STATE(34.0f, G->cu_shal_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(825245, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:50
void cu_shal_walk12 ()
{
	QCPP_ENTERF(24242, 3);
	// void() cu_shal_walk12    =[      $walk1,       cu_shal_walk1    ] {cu_ai_walk(5);}
	QCPP_STATE(23.0f, G->cu_shal_walk1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(825249, 1, qct::cu_ai_walk);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:52
void cu_shal_run1 ()
{
	QCPP_ENTERF(24243, 3);
	// void() cu_shal_run1     =[      $walk2,       cu_shal_run2    ] {cu_ai_run(6);}
	QCPP_STATE(24.0f, G->cu_shal_run2);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(825253, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:53
void cu_shal_run2 ()
{
	QCPP_ENTERF(24244, 3);
	// void() cu_shal_run2     =[      $walk3,       cu_shal_run3    ] {cu_ai_run(4);}
	QCPP_STATE(25.0f, G->cu_shal_run3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(825257, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:54
void cu_shal_run3 ()
{
	QCPP_ENTERF(24245, 3);
	// void() cu_shal_run3     =[      $walk4,       cu_shal_run4    ] {cu_ai_run(0);}
	QCPP_STATE(26.0f, G->cu_shal_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(825261, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:55
void cu_shal_run4 ()
{
	QCPP_ENTERF(24246, 3);
	// void() cu_shal_run4     =[      $walk5,       cu_shal_run5    ] {cu_ai_run(0);}
	QCPP_STATE(27.0f, G->cu_shal_run5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(825265, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:56
void cu_shal_run5 ()
{
	QCPP_ENTERF(24247, 3);
	// void() cu_shal_run5     =[      $walk6,       cu_shal_run6    ] {cu_ai_run(0);}
	QCPP_STATE(28.0f, G->cu_shal_run6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(825269, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:57
void cu_shal_run6 ()
{
	QCPP_ENTERF(24248, 3);
	// void() cu_shal_run6     =[      $walk7,       cu_shal_run7    ] {cu_ai_run(0);}
	QCPP_STATE(29.0f, G->cu_shal_run7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(825273, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:58
void cu_shal_run7 ()
{
	QCPP_ENTERF(24249, 3);
	// void() cu_shal_run7     =[      $walk8,       cu_shal_run8    ] {cu_ai_run(5);}
	QCPP_STATE(30.0f, G->cu_shal_run8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(825277, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:59
void cu_shal_run8 ()
{
	QCPP_ENTERF(24250, 3);
	// void() cu_shal_run8     =[      $walk9,       cu_shal_run9    ] {cu_ai_run(6);}
	QCPP_STATE(31.0f, G->cu_shal_run9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(825281, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:60
void cu_shal_run9 ()
{
	QCPP_ENTERF(24251, 3);
	// void() cu_shal_run9     =[      $walk10,       cu_shal_run10    ] {cu_ai_run(5);}
	QCPP_STATE(32.0f, G->cu_shal_run10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(825285, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:61
void cu_shal_run10 ()
{
	QCPP_ENTERF(24252, 3);
	// void() cu_shal_run10    =[      $walk11,       cu_shal_run11    ] {cu_ai_run(0);}
	QCPP_STATE(33.0f, G->cu_shal_run11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(825289, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:62
void cu_shal_run11 ()
{
	QCPP_ENTERF(24253, 3);
	// void() cu_shal_run11    =[      $walk12,       cu_shal_run12    ] {cu_ai_run(4);}
	QCPP_STATE(34.0f, G->cu_shal_run12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(825293, 1, qct::cu_ai_run);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:63
void cu_shal_run12 ()
{
	QCPP_ENTERF(24254, 3);
	bool t0;
	// void() cu_shal_run12    =[      $walk1,       cu_shal_run1    ] {cu_ai_run(5);
	QCPP_STATE(23.0f, G->cu_shal_run1);
	qc::cu_ai_run(5.0f);
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "shalrath/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55608, "shalrath/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:68
void cu_shal_attack1 ()
{
	QCPP_ENTERF(24255, 7);
	// void() cu_shal_attack1     =[      $attack1,       cu_shal_attack2    ] {
	QCPP_STATE(0.0f, G->cu_shal_attack2);
	// sound (self, cu_CHAN_VOICE, "shalrath/attack.wav", 1, cu_ATTN_NORM);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55605, "shalrath/attack.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(825314, 5, qct::sound);
	// cu_ai_face();
	QCPP_CALL(825315, 0, qct::cu_ai_face);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:72
void cu_shal_attack2 ()
{
	QCPP_ENTERF(24256, 2);
	// void() cu_shal_attack2     =[      $attack2,       cu_shal_attack3    ] {cu_ai_face();}
	QCPP_STATE(1.0f, G->cu_shal_attack3);
	QCPP_CALL(825318, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:73
void cu_shal_attack3 ()
{
	QCPP_ENTERF(24257, 2);
	// void() cu_shal_attack3     =[      $attack3,       cu_shal_attack4    ] {cu_ai_face();}
	QCPP_STATE(2.0f, G->cu_shal_attack4);
	QCPP_CALL(825321, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:74
void cu_shal_attack4 ()
{
	QCPP_ENTERF(24258, 2);
	// void() cu_shal_attack4     =[      $attack4,       cu_shal_attack5    ] {cu_ai_face();}
	QCPP_STATE(3.0f, G->cu_shal_attack5);
	QCPP_CALL(825324, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:75
void cu_shal_attack5 ()
{
	QCPP_ENTERF(24259, 2);
	// void() cu_shal_attack5     =[      $attack5,       cu_shal_attack6    ] {cu_ai_face();}
	QCPP_STATE(4.0f, G->cu_shal_attack6);
	QCPP_CALL(825327, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:76
void cu_shal_attack6 ()
{
	QCPP_ENTERF(24260, 2);
	// void() cu_shal_attack6     =[      $attack6,       cu_shal_attack7    ] {cu_ai_face();}
	QCPP_STATE(5.0f, G->cu_shal_attack7);
	QCPP_CALL(825330, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:77
void cu_shal_attack7 ()
{
	QCPP_ENTERF(24261, 2);
	// void() cu_shal_attack7     =[      $attack7,       cu_shal_attack8    ] {
	QCPP_STATE(6.0f, G->cu_shal_attack8);
	// cu_ai_face();
	qc::cu_ai_face();
	// if (cu_skill == 3)
	if (G->cu_skill == 3.0f)
	{
		// self.dest = cu_enemy_vispos();
		QSETV(OFS_RETURN, qc::cu_enemy_vispos());
		QSETV3(G->self, fld::dest, 825337, QV(OFS_RETURN));
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:82
void cu_shal_attack8 ()
{
	QCPP_ENTERF(24262, 2);
	float t0;
	// void() cu_shal_attack8     =[      $attack8,       cu_shal_attack9    ] {
	QCPP_STATE(7.0f, G->cu_shal_attack9);
	// cu_ai_face();
	qc::cu_ai_face();
	// if (cu_skill == 3 && cu_visible(self.enemy))
	t0 = G->cu_skill == 3.0f;
	if (QI(t0))
	{
		F(OFS_RETURN) = qc::cu_visible(QI(QF(E(G->self)->enemy)));
	}
	if (t0 && F(OFS_RETURN))
	{
		// self.dest = cu_enemy_vispos();
		QSETV(OFS_RETURN, qc::cu_enemy_vispos());
		QSETV3(G->self, fld::dest, 825349, QV(OFS_RETURN));
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:87
void cu_shal_attack9 ()
{
	QCPP_ENTERF(24263, 2);
	// void() cu_shal_attack9     =[      $attack9,       cu_shal_attack10   ] {cu_ShalMissile();}
	QCPP_STATE(8.0f, G->cu_shal_attack10);
	QCPP_CALL(825353, 0, qct::cu_ShalMissile);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:88
void cu_shal_attack10 ()
{
	QCPP_ENTERF(24264, 2);
	// void() cu_shal_attack10    =[      $attack10,      cu_shal_attack11   ] {cu_ai_face();}
	QCPP_STATE(9.0f, G->cu_shal_attack11);
	QCPP_CALL(825356, 0, qct::cu_ai_face);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:89
void cu_shal_attack11 ()
{
	QCPP_ENTERF(24265, 2);
	// void() cu_shal_attack11    =[      $attack11,      cu_shal_run1   ] {}
	QCPP_STATE(10.0f, G->cu_shal_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:91
void cu_shal_pain1 ()
{
	QCPP_ENTERF(24266, 2);
	// void() cu_shal_pain1       =[      $pain1, cu_shal_pain2      ] {}
	QCPP_STATE(11.0f, G->cu_shal_pain2);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:92
void cu_shal_pain2 ()
{
	QCPP_ENTERF(24267, 2);
	// void() cu_shal_pain2       =[      $pain2, cu_shal_pain3      ] {}
	QCPP_STATE(12.0f, G->cu_shal_pain3);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:93
void cu_shal_pain3 ()
{
	QCPP_ENTERF(24268, 2);
	// void() cu_shal_pain3       =[      $pain3, cu_shal_pain4      ] {}
	QCPP_STATE(13.0f, G->cu_shal_pain4);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:94
void cu_shal_pain4 ()
{
	QCPP_ENTERF(24269, 2);
	// void() cu_shal_pain4       =[      $pain4, cu_shal_pain5      ] {}
	QCPP_STATE(14.0f, G->cu_shal_pain5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:95
void cu_shal_pain5 ()
{
	QCPP_ENTERF(24270, 2);
	// void() cu_shal_pain5       =[      $pain5, cu_shal_run1      ] {}
	QCPP_STATE(15.0f, G->cu_shal_run1);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:97
void cu_shal_death1 ()
{
	QCPP_ENTERF(24271, 2);
	// void() cu_shal_death1      =[      $death1,        cu_shal_death2     ] {}
	QCPP_STATE(16.0f, G->cu_shal_death2);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:98
void cu_shal_death2 ()
{
	QCPP_ENTERF(24272, 4);
	// void() cu_shal_death2      =[      $death2,        cu_shal_death3     ] {self.solid = cu_SOLID_NOT;}
	QCPP_STATE(17.0f, G->cu_shal_death3);
	QSETF(G->self, fld::solid, 825373, 0.0f);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:99
void cu_shal_death3 ()
{
	QCPP_ENTERF(24273, 2);
	// void() cu_shal_death3      =[      $death3,        cu_shal_death4     ] {}
	QCPP_STATE(18.0f, G->cu_shal_death4);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:100
void cu_shal_death4 ()
{
	QCPP_ENTERF(24274, 2);
	// void() cu_shal_death4      =[      $death4,        cu_shal_death5     ] {}
	QCPP_STATE(19.0f, G->cu_shal_death5);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:101
void cu_shal_death5 ()
{
	QCPP_ENTERF(24275, 2);
	// void() cu_shal_death5      =[      $death5,        cu_shal_death6     ] {}
	QCPP_STATE(20.0f, G->cu_shal_death6);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:102
void cu_shal_death6 ()
{
	QCPP_ENTERF(24276, 2);
	// void() cu_shal_death6      =[      $death6,        cu_shal_death7     ] {}
	QCPP_STATE(21.0f, G->cu_shal_death7);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:103
void cu_shal_death7 ()
{
	QCPP_ENTERF(24277, 2);
	// void() cu_shal_death7      =[      $death7,        cu_SUB_Null    ] {}
	QCPP_STATE(22.0f, G->cu_SUB_Null);
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:107
void cu_shalrath_pain (int, float)
{
	QCPP_ENTERF(24278, 3);
	// if (self.health <= 0) return;
	if (E(G->self)->health <= 0.0f)
	{
		QCPP_LEAVE(); return;
	}
	// if (self.cu_pain_finished > time) return;
	if (E(G->self)->cu_pain_finished > G->time)
	{
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_VOICE, "shalrath/pain.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55609, "shalrath/pain.wav"), 1.0f, G->TRUE_);
	// cu_shal_pain1();
	qc::cu_shal_pain1();
	// cu_PainFinished(3);
	qc::cu_PainFinished(3.0f);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:118
void cu_shalrath_die ()
{
	QCPP_ENTERF(24279, 3);
	// if (self.health < -90)
	if (E(G->self)->health < -90.0f)
	{
		// cu_Gib ("progs/h_shal.mdl", self.health);
		qc::cu_Gib(QSTR(53715, "progs/h_shal.mdl"), E(G->self)->health);
		// return;
		QCPP_LEAVE(); return;
	}
	// sound (self, cu_CHAN_VOICE, "shalrath/death.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->VR_ATT_DAGGER_, QSTR(55607, "shalrath/death.wav"), 1.0f, G->TRUE_);
	// cu_shal_death1();
	qc::cu_shal_death1();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:137
void cu_ShalMissileExplode ()
{
	QCPP_ENTERF(24280, 6);
	// cu_T_RadiusDamage (self, self.cu_trueowner, 40, world, cu_DMGTYPE_EXPLOSION); // QVR: the parameter's default, explicit
	F(OFS_PARM1) = QF(E(G->self)->cu_trueowner);
	I(OFS_PARM0) = G->self;
	F(OFS_PARM2) = 40.0f;
	I(OFS_PARM3) = G->world;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(825424, 5, qct::cu_T_RadiusDamage);
	// cu_T_ExplosiveTouch();
	QCPP_CALL(825425, 0, qct::cu_T_ExplosiveTouch);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:145
void cu_ShalMissileTouch ()
{
	QCPP_ENTERF(24281, 1);
	float t0;
	// if (cu_CheckProjectilePassthru()) return;
	t0 = qc::cu_CheckProjectilePassthru() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;  // don't explode on owner
		QCPP_LEAVE(); return;
	}
	// if (other.cu_type == "zombie")
	if (QCPP_SEQ(E(G->other)->cu_type, QSTR(55627, "zombie")))
	{
		// cu_T_Damage (other, self, self.cu_trueowner, other.health + 25);
		qc::cu_T_Damage(G->other, G->self, QI(QF(E(G->self)->cu_trueowner)), E(G->other)->health + 25.0f, 0.0f);
		// else if (other.cu_type == "zombie")
	}
	else if (QCPP_SEQ(E(G->other)->cu_type, QSTR(55627, "zombie")))
	{
		// cu_T_Damage (other, self, self.cu_trueowner, 24);
		qc::cu_T_Damage(G->other, G->self, QI(QF(E(G->self)->cu_trueowner)), 24.0f, 0.0f);
	}
	// cu_ShalMissileExplode();
	qc::cu_ShalMissileExplode();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:159
glm::vec3 cu_ShalTurnToward (glm::vec3 cu_targ, float cu_turnrate)
{
	QCPP_ENTERF(24282, 5);
	float t1;
	glm::vec3 cu_vel, cu_aimdir, cu_temp, cu_temp2, cu_out;
	// cu_temp = cu_targ + '0 0 10';
	cu_temp = cu_targ + glm::vec3(0.0f, 0.0f, 10.0f);
	// cu_aimdir = cu_temp - self.origin;
	cu_aimdir = cu_temp - E(G->self)->origin;
	// cu_aimdir = normalize(cu_aimdir);
	cu_aimdir = qbi::normalize(cu_aimdir);
	// cu_vel = normalize(self.velocity);
	cu_vel = qbi::normalize(E(G->self)->velocity);
	// cu_temp = cu_CrossProduct(cu_vel, cu_aimdir);
	cu_temp = qc::cu_CrossProduct(cu_vel, cu_aimdir);
	// if (fabs(cu_temp_z) > 0.92)
	t1 = qbi::fabs(cu_temp.z) > 0.920000017f;
	if (QI(t1))
	{
		// cu_temp_z *= 4;
		cu_temp.z = cu_temp.z * 4.0f;
		// cu_temp = normalize(cu_temp);
		cu_temp = qbi::normalize(cu_temp);
	}
	// cu_out = cu_rotateVectorAround(cu_vel, cu_temp, cu_turnrate * cu_SHAL_BALL_THINK_RATE);
	cu_out = qc::cu_rotateVectorAround(cu_vel, cu_temp, cu_turnrate * G->VR_MELEE_RELOAD_FROM_);
	// cu_temp2 = cu_CrossProduct(cu_out, cu_aimdir);
	cu_temp2 = qc::cu_CrossProduct(cu_out, cu_aimdir);
	// if ((cu_temp * cu_temp2) < 0)
	if (qdot(cu_temp, cu_temp2) < 0.0f)
	{
		// return cu_aimdir;
		return QRET(cu_aimdir);
	}
	// return cu_out;
	return QRET(cu_out);
}

// copper/cu_m_shalrath.qc:185
void cu_ShalHome ()
{
	QCPP_ENTERF(24283, 3);
	float cu_dist, cu_rate, cu_dot, t0;
	int t1 = I(77503); // (read before written on a path: the VM's slot)
	glm::vec3 v0;
	// if (self.cu_lifetime_finished < time)
	if (E(G->self)->cu_lifetime_finished < G->time)
	{
		// cu_ShalMissileExplode();
		qc::cu_ShalMissileExplode();
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!cu_alive(self.enemy))
	t0 = qc::cu_alive(QI(QF(E(G->self)->enemy)));
	if (!QI(t0))
	{
		// self.think = cu_ShalMissileExplode;
		QSETI(G->self, fld::think, 825503, G->cu_ShalMissileExplode);
		// self.nextthink = self.cu_lifetime_finished;
		QSETF(G->self, fld::nextthink, 825506, E(G->self)->cu_lifetime_finished);
		// return;
		QCPP_LEAVE(); return;
	}
	// if (!self.deadflag)
	if (!QI(E(G->self)->deadflag))
	{
		// if ( self.owner.health <= 0  // if our mama dies
		t0 = E(E(G->self)->owner)->health <= 0.0f;
		// || self.owner.cu_customflags & cu_CFL_PLUNGE ) // or falls in a hole
		if (!QI(t0))
		{
			t1 = QI((float)((int)E(E(G->self)->owner)->cu_customflags & (int)G->QVR_VRBITS0_OFFHAND_RELOADING_));
		}
		if (t0 || QF(t1))
		{
			// self.deadflag = cu_TRUE;
			QSETF(G->self, fld::deadflag, 825520, G->TRUE_);
			// setmodel(self, VR_ModelOr("progs/v_spike2.mdl", "progs/v_spike.mdl")); // stop sparkling
			I(OFS_RETURN) = qc::VR_ModelOr(QSTR(76132, "progs/v_spike2.mdl"), QSTR(55604, "progs/v_spike.mdl"));
			QBUILTIN(qb::setmodel, G->self, F(OFS_RETURN));
			// setsize(self, cu_VEC_ORIGIN, cu_VEC_ORIGIN);
			QBUILTIN(qb::setsize, G->self, G->VEC_ORIGIN_, G->VEC_ORIGIN_);
		}
		// self.think = cu_ShalHome;
	}
	QSETI(G->self, fld::think, 825532, G->cu_ShalHome);
	// self.nextthink = time + cu_SHAL_BALL_THINK_RATE;
	QSETF(G->self, fld::nextthink, 825535, G->time + G->VR_MELEE_RELOAD_FROM_);
	// cu_rate = cu_SHAL_BALL_TURN_RATE;
	cu_rate = G->cu_SHAL_BALL_TURN_RATE;
	// cu_dot = normalize(self.velocity) * normalize(self.enemy.origin - self.origin);
	QSETV(OFS_RETURN, qbi::normalize(E(G->self)->velocity));
	QSETV(OFS_PARM0, E(E(G->self)->enemy)->origin - E(G->self)->origin);
	v0 = QV(OFS_RETURN);
	QCPP_BUILTIN(825545, 1, 8); // normalize
	cu_dot = qdot(v0, QV(OFS_RETURN));
	// self.owner = self.cu_trueowner;
	QSETI(G->self, fld::owner, 825548, E(G->self)->cu_trueowner);
	// cu_dist = vlen(self.enemy.origin - self.origin);
	cu_dist = qbi::vlen(E(E(G->self)->enemy)->origin - E(G->self)->origin);
	// cu_dist = cu_saturate( (cu_dist-200) / 600 );
	cu_dist = qc::cu_saturate((cu_dist + -200.0f) / 600.0f);
	// if (cu_skill < 3)
	if (G->cu_skill < 3.0f)
	{
		// || cu_has_invis(self.enemy)   // if target is invis
		t0 = E(G->self)->deadflag;
		t1 = QI(t0 != 0.0f);
		if (!t1)
		{
			F(OFS_RETURN) = qc::cu_has_invis(QI(QF(E(G->self)->enemy)));
		}
		t0 = t0 || F(OFS_RETURN);
		// || pointcontents(self.origin) < cu_CONTENT_SOLID ) // if voreball is underwater
		if (!QI(t0))
		{
			QBUILTIN(qb::pointcontents, E(G->self)->origin);
			t1 = QI(F(OFS_RETURN) < G->CONTENT_SOLID_);
		}
		if (t0 || QF(t1))
		{
			// if (cu_dot > 0)
			if (cu_dot > 0.0f)
			{
				// cu_rate *= cu_max(1, 1.5 * (1 - cu_dot));
				cu_rate = cu_rate * qc::cu_max(1.0f, 1.5f * (1.0f - cu_dot));
			}
			// self.velocity = cu_SHAL_BALL_VEL * cu_ShalTurnToward(self.enemy.origin, cu_rate * 0.33);
			QSETV(OFS_RETURN, qc::cu_ShalTurnToward(E(E(G->self)->enemy)->origin, cu_rate * 0.330000013f));
			QSETV3(G->self, fld::velocity, 825588, G->VR_GRENSHOT_KNOCK_MIN_ * QV(OFS_RETURN));
			// else // good homing (full turn rate):
			// if (cu_dot < 0)
		}
		else
		{
			if (cu_dot < 0.0f)
			{
				// cu_rate *= cu_min(1.4, 1.4 + fabs(cu_dot));
				t0 = 1.39999998f + qbi::fabs(cu_dot);
				cu_rate = cu_rate * qc::cu_min(1.39999998f, t0);
			}
			// self.velocity = cu_SHAL_BALL_VEL * cu_ShalTurnToward(self.enemy.origin, cu_rate);
			QSETV(OFS_RETURN, qc::cu_ShalTurnToward(E(E(G->self)->enemy)->origin, cu_rate));
			QSETV3(G->self, fld::velocity, 825605, G->VR_GRENSHOT_KNOCK_MIN_ * QV(OFS_RETURN));
			// self.velocity *= 1 + cu_dist;
		}
		v0 = E(G->self)->velocity * (1.0f + cu_dist);
		QSETV3(G->self, fld::velocity, 825610, v0);
		// self.velocity += cu_Vector(cu_crandom(),cu_crandom(),cu_crandom()) * 16;
		t0 = qc::cu_crandom();
		t1 = QI(qc::cu_crandom());
		F(OFS_RETURN) = qc::cu_crandom();
		v0 = qc::cu_Vector(t0, QF(t1), F(OFS_RETURN)) * 16.0f;
		QSETV3(G->self, fld::velocity, 825624, E(G->self)->velocity + v0);
		// else
		// cu_enemy_vis = cu_visible(self.enemy);
	}
	else
	{
		G->cu_enemy_vis = qc::cu_visible(QI(QF(E(G->self)->enemy)));
		// self.cu_dest2 = self.dest;
		QSETV3(G->self, fld::cu_dest2, 825631, E(G->self)->dest);
		// if (cu_enemy_vis) // go straight to follow player around corners
		if (G->cu_enemy_vis != 0.0f)
		{
			// self.dest = self.enemy.origin;
			v0 = E(E(G->self)->enemy)->origin;
			QSETV3(G->self, fld::dest, 825637, v0);
			// else if (self.cu_dest2 == self.dest)
		}
		else if (qveq(E(G->self)->cu_dest2, E(G->self)->dest))
		{
			// self.cu_oldvelocity = self.velocity;
			QSETV3(G->self, fld::cu_oldvelocity, 825645, E(G->self)->velocity);
			// return;
			QCPP_LEAVE(); return;
		}
		// || pointcontents(self.origin) < cu_CONTENT_SOLID )
		t0 = E(G->self)->deadflag;
		t1 = QI(t0 != 0.0f);
		if (!t1)
		{
			QBUILTIN(qb::pointcontents, E(G->self)->origin);
			t1 = QI(F(OFS_RETURN) < G->CONTENT_SOLID_);
		}
		if (t0 || QF(t1))
		{
			// if (cu_dot > 0)
			if (cu_dot > 0.0f)
			{
				// cu_rate *= cu_max(1, 1.5 * (1 - cu_dot));
				cu_rate = cu_rate * qc::cu_max(1.0f, 1.5f * (1.0f - cu_dot));
			}
			// self.velocity = cu_SHAL_BALL_VEL * cu_ShalTurnToward(self.cu_dest2, cu_rate * 0.5);
			QSETV(OFS_RETURN, qc::cu_ShalTurnToward(E(G->self)->cu_dest2, cu_rate * 0.5f));
			QSETV3(G->self, fld::velocity, 825669, G->VR_GRENSHOT_KNOCK_MIN_ * QV(OFS_RETURN));
			// else // evile homing
			// self.velocity = cu_SHAL_BALL_VEL * normalize(self.cu_dest2 + '0 0 10' - self.origin);
		}
		else
		{
			QSETV(OFS_RETURN, qbi::normalize((E(G->self)->cu_dest2 + glm::vec3(0.0f, 0.0f, 10.0f)) - E(G->self)->origin));
			QSETV3(G->self, fld::velocity, 825678, G->VR_GRENSHOT_KNOCK_MIN_ * QV(OFS_RETURN));
			// self.velocity *= 1 + cu_dist;
		}
		v0 = E(G->self)->velocity * (1.0f + cu_dist);
		QSETV3(G->self, fld::velocity, 825683, v0);
		// self.velocity += cu_Vector(cu_crandom(),cu_crandom(),cu_crandom()) * 16;
		t0 = qc::cu_crandom();
		t1 = QI(qc::cu_crandom());
		F(OFS_RETURN) = qc::cu_crandom();
		v0 = qc::cu_Vector(t0, QF(t1), F(OFS_RETURN)) * 16.0f;
		QSETV3(G->self, fld::velocity, 825697, E(G->self)->velocity + v0);
		// self.cu_oldvelocity = self.velocity;
	}
	QSETV3(G->self, fld::cu_oldvelocity, 825700, E(G->self)->velocity);
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:307
void cu_ShalMissile ()
{
	QCPP_ENTERF(24284, 10);
	float t2;
	int cu_missile;
	glm::vec3 cu_dir, v0;
	// self.effects = self.effects | cu_EF_MUZZLEFLASH;
	QSETF(G->self, fld::effects, 825705, (float)((int)E(G->self)->effects | (int)G->VR_ATT_DAGGER_));
	// sound (self, cu_CHAN_WEAPON, "shalrath/attack2.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self, G->TRUE_, QSTR(55606, "shalrath/attack2.wav"), 1.0f, G->TRUE_);
	// makevectors(self.angles);
	QBUILTIN(qb::makevectors, E(G->self)->angles);
	// cu_dir = (cu_enemy_vispos() + '0 0 10') - self.origin + cu_enemy_aim_vertical();
	v0 = qc::cu_enemy_vispos() + glm::vec3(0.0f, 0.0f, 10.0f);
	v0 = v0 - E(G->self)->origin;
	cu_dir = v0 + qc::cu_enemy_aim_vertical();
	// cu_dir = normalize(cu_dir);
	cu_dir = qbi::normalize(cu_dir);
	// if (cu_angledif(self.ideal_yaw, self.angles_y) > 80)
	t2 = qc::cu_angledif(E(G->self)->ideal_yaw, E(G->self)->angles.y) > 80.0f;
	if (QI(t2))
	{
		// cu_dir_x = v_forward_x;
		cu_dir.x = G->v_forward.x;
		// cu_dir_y = v_forward_y;
		cu_dir.y = G->v_forward.y;
		// cu_dir = normalize(cu_dir);
		cu_dir = qbi::normalize(cu_dir);
	}
	// cu_missile = cu_launch_projectile(self.origin + '0 0 10' + v_forward * 16, cu_dir * cu_SHAL_BALL_VEL, "voreball");
	v0 = (E(G->self)->origin + glm::vec3(0.0f, 0.0f, 10.0f)) + (G->v_forward * 16.0f);
	cu_missile = qc::cu_launch_projectile(v0, cu_dir * G->VR_GRENSHOT_KNOCK_MIN_, QSTR(76133, "voreball"));
	// cu_SUB_ChangeModel (cu_missile, "progs/v_spike.mdl");
	qc::cu_SUB_ChangeModel(cu_missile, QSTR(55604, "progs/v_spike.mdl"));
	// cu_missile.avelocity = '300 300 300';
	QSETV3(cu_missile, fld::avelocity, 825747, glm::vec3(300.0f, 300.0f, 300.0f));
	// cu_missile.nextthink = time + 0.1;
	QSETF(cu_missile, fld::nextthink, 825750, G->time + 0.100000001f);
	// cu_missile.think = cu_ShalHome;
	QSETI(cu_missile, fld::think, 825752, G->cu_ShalHome);
	// cu_missile.enemy = self.enemy;
	QSETI(cu_missile, fld::enemy, 825755, E(G->self)->enemy);
	// cu_missile.touch = cu_ShalMissileTouch;
	QSETI(cu_missile, fld::touch, 825757, G->cu_ShalMissileTouch);
	// cu_missile.cu_lifetime_finished = time + 30;  // blow up after a while
	QSETF(cu_missile, fld::cu_lifetime_finished, 825760, G->time + 30.0f);
	// if (cu_skill == 3) cu_missile.dest = self.dest;
	if (G->cu_skill == 3.0f)
	{
		QSETV3(cu_missile, fld::dest, 825765, E(G->self)->dest);
	}
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:341
void cu_monster_shalrath_spawn ()
{
	QCPP_ENTERF(24285, 7);
	// self.classname = "monster_shalrath";
	QSETI(G->self, fld::classname, 825768, QSTR(53653, "monster_shalrath"));
	// self.solid = cu_SOLID_SLIDEBOX;
	QSETF(G->self, fld::solid, 825770, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/shalrath.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55477, "progs/shalrath.mdl"));
	// setsize (self, cu_VEC_HULL2_MIN, cu_VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// self.health = 400;
	QSETF(G->self, fld::health, 825779, 400.0f);
	// self.cu_th_stand = cu_shal_stand;
	QSETI(G->self, fld::cu_th_stand, 825781, G->cu_shal_stand);
	// self.cu_th_walk = cu_shal_walk1;
	QSETI(G->self, fld::cu_th_walk, 825783, G->cu_shal_walk1);
	// self.cu_th_run = cu_shal_run1;
	QSETI(G->self, fld::cu_th_run, 825785, G->cu_shal_run1);
	// self.cu_th_die = cu_shalrath_die;
	QSETI(G->self, fld::cu_th_die, 825787, G->cu_shalrath_die);
	// self.cu_th_pain = cu_shalrath_pain;
	QSETI(G->self, fld::cu_th_pain, 825789, G->cu_shalrath_pain);
	// self.cu_th_missile = cu_shal_attack1;
	QSETI(G->self, fld::cu_th_missile, 825791, G->cu_shal_attack1);
	// self.cu_th_checkattack = cu_CheckAttack;
	QSETI(G->self, fld::cu_th_checkattack, 825793, G->cu_CheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was exploded by a Vore";
		QSETI(G->self, fld::deathtype, 825798, QSTR(76134, "was exploded by a Vore"));
	}
	// cu_walkmonster_start();
	qc::cu_walkmonster_start();
	// }
	QCPP_LEAVE(); return;
}

// copper/cu_m_shalrath.qc:368
void cu_monster_shalrath_spawner ()
{
	QCPP_ENTERF(24286, 2);
	// void() cu_monster_shalrath_spawner = {cu_mon_spawner_use(cu_monster_shalrath_spawn);}
	I(OFS_PARM0) = G->cu_monster_shalrath_spawn;
	QCPP_CALL(825803, 1, qct::cu_mon_spawner_use);
	QCPP_LEAVE(); return;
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
	QCPP_ENTERF(24287, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster() != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		QCPP_LEAVE(); return;
	}
	// precache_model2 ("progs/shalrath.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55477, "progs/shalrath.mdl"));
	// precache_model2 ("progs/h_shal.mdl");
	QBUILTIN(qb::precache_model2, QSTR(53715, "progs/h_shal.mdl"));
	// precache_model2 ("progs/v_spike.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55604, "progs/v_spike.mdl"));
	// precache_model2 (VR_ModelOr("progs/v_spike2.mdl", "progs/v_spike.mdl"));
	QBUILTIN(qb::precache_model2, QF(qc::VR_ModelOr(QSTR(76132, "progs/v_spike2.mdl"), QSTR(55604, "progs/v_spike.mdl"))));
	// precache_sound2 ("shalrath/attack.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55605, "shalrath/attack.wav"));
	// precache_sound2 ("shalrath/attack2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55606, "shalrath/attack2.wav"));
	// precache_sound2 ("shalrath/death.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55607, "shalrath/death.wav"));
	// precache_sound2 ("shalrath/idle.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55608, "shalrath/idle.wav"));
	// precache_sound2 ("shalrath/pain.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55609, "shalrath/pain.wav"));
	// precache_sound2 ("shalrath/sight.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53654, "shalrath/sight.wav"));
	// self.health = 400;
	QSETF(G->self, fld::health, 825841, 400.0f);
	// setsize (self, cu_VEC_HULL2_MIN, cu_VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// if ( cu_monster_spawnsetup( cu_monster_shalrath_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_shalrath_spawner) != 0.0f;
	if (QI(t0))
	{
		QCPP_LEAVE(); return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_shalrath_spawn();
	qc::cu_monster_shalrath_spawn();
	// }
	QCPP_LEAVE(); return;
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_shal_stand ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_stand ();
	QCPP_DONEG();
}
void cu_shal_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk1 ();
	QCPP_DONEG();
}
void cu_shal_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk2 ();
	QCPP_DONEG();
}
void cu_shal_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk3 ();
	QCPP_DONEG();
}
void cu_shal_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk4 ();
	QCPP_DONEG();
}
void cu_shal_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk5 ();
	QCPP_DONEG();
}
void cu_shal_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk6 ();
	QCPP_DONEG();
}
void cu_shal_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk7 ();
	QCPP_DONEG();
}
void cu_shal_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk8 ();
	QCPP_DONEG();
}
void cu_shal_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk9 ();
	QCPP_DONEG();
}
void cu_shal_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk10 ();
	QCPP_DONEG();
}
void cu_shal_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk11 ();
	QCPP_DONEG();
}
void cu_shal_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_walk12 ();
	QCPP_DONEG();
}
void cu_shal_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run1 ();
	QCPP_DONEG();
}
void cu_shal_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run2 ();
	QCPP_DONEG();
}
void cu_shal_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run3 ();
	QCPP_DONEG();
}
void cu_shal_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run4 ();
	QCPP_DONEG();
}
void cu_shal_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run5 ();
	QCPP_DONEG();
}
void cu_shal_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run6 ();
	QCPP_DONEG();
}
void cu_shal_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run7 ();
	QCPP_DONEG();
}
void cu_shal_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run8 ();
	QCPP_DONEG();
}
void cu_shal_run9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run9 ();
	QCPP_DONEG();
}
void cu_shal_run10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run10 ();
	QCPP_DONEG();
}
void cu_shal_run11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run11 ();
	QCPP_DONEG();
}
void cu_shal_run12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_run12 ();
	QCPP_DONEG();
}
void cu_shal_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack1 ();
	QCPP_DONEG();
}
void cu_shal_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack2 ();
	QCPP_DONEG();
}
void cu_shal_attack3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack3 ();
	QCPP_DONEG();
}
void cu_shal_attack4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack4 ();
	QCPP_DONEG();
}
void cu_shal_attack5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack5 ();
	QCPP_DONEG();
}
void cu_shal_attack6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack6 ();
	QCPP_DONEG();
}
void cu_shal_attack7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack7 ();
	QCPP_DONEG();
}
void cu_shal_attack8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack8 ();
	QCPP_DONEG();
}
void cu_shal_attack9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack9 ();
	QCPP_DONEG();
}
void cu_shal_attack10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack10 ();
	QCPP_DONEG();
}
void cu_shal_attack11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_attack11 ();
	QCPP_DONEG();
}
void cu_shal_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_pain1 ();
	QCPP_DONEG();
}
void cu_shal_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_pain2 ();
	QCPP_DONEG();
}
void cu_shal_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_pain3 ();
	QCPP_DONEG();
}
void cu_shal_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_pain4 ();
	QCPP_DONEG();
}
void cu_shal_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_pain5 ();
	QCPP_DONEG();
}
void cu_shal_death1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_death1 ();
	QCPP_DONEG();
}
void cu_shal_death2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_death2 ();
	QCPP_DONEG();
}
void cu_shal_death3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_death3 ();
	QCPP_DONEG();
}
void cu_shal_death4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_death4 ();
	QCPP_DONEG();
}
void cu_shal_death5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_death5 ();
	QCPP_DONEG();
}
void cu_shal_death6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_death6 ();
	QCPP_DONEG();
}
void cu_shal_death7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_shal_death7 ();
	QCPP_DONEG();
}
void cu_shalrath_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_shalrath_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_shalrath_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_shalrath_die ();
	QCPP_DONEG();
}
void cu_ShalMissileExplode ()
{
	float *const qg = qcvm->globals;
	qc::cu_ShalMissileExplode ();
	QCPP_DONEG();
}
void cu_ShalMissileTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_ShalMissileTouch ();
	QCPP_DONEG();
}
void cu_ShalTurnToward ()
{
	float *const qg = qcvm->globals;
	const glm::vec3 r = qc::cu_ShalTurnToward (QV(OFS_PARM0), F(OFS_PARM1));
	QSETV(OFS_RETURN, r);
}
void cu_ShalHome ()
{
	float *const qg = qcvm->globals;
	qc::cu_ShalHome ();
	QCPP_DONEG();
}
void cu_ShalMissile ()
{
	float *const qg = qcvm->globals;
	qc::cu_ShalMissile ();
	QCPP_DONEG();
}
void cu_monster_shalrath_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_shalrath_spawn ();
	QCPP_DONEG();
}
void cu_monster_shalrath_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_shalrath_spawner ();
	QCPP_DONEG();
}
void cu_monster_shalrath ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_shalrath ();
	QCPP_DONEG();
}
} // namespace qct
