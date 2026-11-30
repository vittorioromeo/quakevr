// orig_mon_shalrath.cpp -- the game code of QuakeC's orig_mon_shalrath.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/orig_mon.h"
#include "decls/base.h"
#include "decls/combat.h"
#include "decls/frikbot.h"
#include "decls/honey.h"
#include "decls/player.h"
#include "decls/vr.h"
#include "decls/vr_mg3.h"
#include "decls/weapons.h"
#include "gview/orig_mon_shalrath.h"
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
constexpr int spawn = 13;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int WriteVec3 = 273;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int shal_stand = 5826;
constexpr int shal_walk1 = 5827;
constexpr int shal_walk2 = 5828;
constexpr int shal_walk3 = 5829;
constexpr int shal_walk4 = 5830;
constexpr int shal_walk5 = 5831;
constexpr int shal_walk6 = 5832;
constexpr int shal_walk7 = 5833;
constexpr int shal_walk8 = 5834;
constexpr int shal_walk9 = 5835;
constexpr int shal_walk10 = 5836;
constexpr int shal_walk11 = 5837;
constexpr int shal_walk12 = 5838;
constexpr int shal_run1 = 5839;
constexpr int shal_run2 = 5840;
constexpr int shal_run3 = 5841;
constexpr int shal_run4 = 5842;
constexpr int shal_run5 = 5843;
constexpr int shal_run6 = 5844;
constexpr int shal_run7 = 5845;
constexpr int shal_run8 = 5846;
constexpr int shal_run9 = 5847;
constexpr int shal_run10 = 5848;
constexpr int shal_run11 = 5849;
constexpr int shal_run12 = 5850;
constexpr int shal_attack1 = 5851;
constexpr int shal_attack2 = 5852;
constexpr int shal_attack3 = 5853;
constexpr int shal_attack4 = 5854;
constexpr int shal_attack5 = 5855;
constexpr int shal_attack6 = 5856;
constexpr int shal_attack7 = 5857;
constexpr int shal_attack8 = 5858;
constexpr int shal_attack9 = 5859;
constexpr int shal_attack10 = 5860;
constexpr int shal_attack11 = 5861;
constexpr int shal_shove1 = 5862;
constexpr int shal_shove2 = 5863;
constexpr int shal_shove3 = 5864;
constexpr int shal_shove4 = 5865;
constexpr int shal_shove5 = 5866;
constexpr int shal_shove6 = 5867;
constexpr int shal_shove7 = 5868;
constexpr int shal_pain1 = 5869;
constexpr int shal_pain2 = 5870;
constexpr int shal_pain3 = 5871;
constexpr int shal_pain4 = 5872;
constexpr int shal_pain5 = 5873;
constexpr int shal_death1 = 5874;
constexpr int shal_death2 = 5875;
constexpr int shal_death3 = 5876;
constexpr int shal_death4 = 5877;
constexpr int shal_death5 = 5878;
constexpr int shal_death6 = 5879;
constexpr int shal_death7 = 5880;
constexpr int shalrath_pain = 5881;
constexpr int shalrath_die = 5882;
constexpr int ShalMissile = 5883;
constexpr int ShalHome = 5884;
constexpr int ShalMissileTouch = 5885;
constexpr int monster_shalrath = 5886;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// orig_mon_shalrath.qc:29
void shal_stand ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_stand, 2);
	// void() shal_stand     =[      $walk1,       shal_stand    ] {ai_stand();};
	QCPP_STATE(23.0f, G->shal_stand);
	QCPP_CALL(360752, 0, qct::ai_stand);
}

// orig_mon_shalrath.qc:31
void shal_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk1, 2);
	bool t0;
	// void() shal_walk1     =[      $walk2,       shal_walk2    ] {
	QCPP_STATE(24.0f, G->shal_walk2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shalrath/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55608, "shalrath/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_walk(6);};
	qc::ai_walk(6.0f);
}

// orig_mon_shalrath.qc:35
void shal_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk2, 3);
	// void() shal_walk2     =[      $walk3,       shal_walk3    ] {ai_walk(4);};
	QCPP_STATE(25.0f, G->shal_walk3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(360769, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:36
void shal_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk3, 3);
	// void() shal_walk3     =[      $walk4,       shal_walk4    ] {ai_walk(0);};
	QCPP_STATE(26.0f, G->shal_walk4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(360773, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:37
void shal_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk4, 3);
	// void() shal_walk4     =[      $walk5,       shal_walk5    ] {ai_walk(0);};
	QCPP_STATE(27.0f, G->shal_walk5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(360777, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:38
void shal_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk5, 3);
	// void() shal_walk5     =[      $walk6,       shal_walk6    ] {ai_walk(0);};
	QCPP_STATE(28.0f, G->shal_walk6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(360781, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:39
void shal_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk6, 3);
	// void() shal_walk6     =[      $walk7,       shal_walk7    ] {ai_walk(0);};
	QCPP_STATE(29.0f, G->shal_walk7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(360785, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:40
void shal_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk7, 3);
	// void() shal_walk7     =[      $walk8,       shal_walk8    ] {ai_walk(5);};
	QCPP_STATE(30.0f, G->shal_walk8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(360789, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:41
void shal_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk8, 3);
	// void() shal_walk8     =[      $walk9,       shal_walk9    ] {ai_walk(6);};
	QCPP_STATE(31.0f, G->shal_walk9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(360793, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:42
void shal_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk9, 3);
	// void() shal_walk9     =[      $walk10,       shal_walk10    ] {ai_walk(5);};
	QCPP_STATE(32.0f, G->shal_walk10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(360797, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:43
void shal_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk10, 3);
	// void() shal_walk10    =[      $walk11,       shal_walk11    ] {ai_walk(0);};
	QCPP_STATE(33.0f, G->shal_walk11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(360801, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:44
void shal_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk11, 3);
	// void() shal_walk11    =[      $walk12,       shal_walk12    ] {ai_walk(4);};
	QCPP_STATE(34.0f, G->shal_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(360805, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:45
void shal_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_walk12, 3);
	// void() shal_walk12    =[      $walk1,       shal_walk1    ] {ai_walk(5);};
	QCPP_STATE(23.0f, G->shal_walk1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(360809, 1, qct::ai_walk);
}

// orig_mon_shalrath.qc:47
void shal_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run1, 2);
	bool t0;
	// void() shal_run1     =[      $walk2,       shal_run2    ] {
	QCPP_STATE(24.0f, G->shal_run2);
	// if(random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound(self, CHAN_VOICE, "shalrath/idle.wav", 1, ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55608, "shalrath/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// ai_run(6);};
	qc::ai_run(6.0f);
}

// orig_mon_shalrath.qc:51
void shal_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run2, 3);
	// void() shal_run2     =[      $walk3,       shal_run3    ] {ai_run(4);};
	QCPP_STATE(25.0f, G->shal_run3);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(360826, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:52
void shal_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run3, 3);
	// void() shal_run3     =[      $walk4,       shal_run4    ] {ai_run(0);};
	QCPP_STATE(26.0f, G->shal_run4);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(360830, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:53
void shal_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run4, 3);
	// void() shal_run4     =[      $walk5,       shal_run5    ] {ai_run(0);};
	QCPP_STATE(27.0f, G->shal_run5);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(360834, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:54
void shal_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run5, 3);
	// void() shal_run5     =[      $walk6,       shal_run6    ] {ai_run(0);};
	QCPP_STATE(28.0f, G->shal_run6);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(360838, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:55
void shal_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run6, 3);
	// void() shal_run6     =[      $walk7,       shal_run7    ] {ai_run(0);};
	QCPP_STATE(29.0f, G->shal_run7);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(360842, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:56
void shal_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run7, 3);
	// void() shal_run7     =[      $walk8,       shal_run8    ] {ai_run(5);};
	QCPP_STATE(30.0f, G->shal_run8);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(360846, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:57
void shal_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run8, 3);
	// void() shal_run8     =[      $walk9,       shal_run9    ] {ai_run(6);};
	QCPP_STATE(31.0f, G->shal_run9);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(360850, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:58
void shal_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run9, 3);
	// void() shal_run9     =[      $walk10,       shal_run10    ] {ai_run(5);};
	QCPP_STATE(32.0f, G->shal_run10);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(360854, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:59
void shal_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run10, 3);
	// void() shal_run10    =[      $walk11,       shal_run11    ] {ai_run(0);};
	QCPP_STATE(33.0f, G->shal_run11);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(360858, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:60
void shal_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run11, 3);
	// void() shal_run11    =[      $walk12,       shal_run12    ] {ai_run(4);};
	QCPP_STATE(34.0f, G->shal_run12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(360862, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:61
void shal_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_run12, 3);
	// void() shal_run12    =[      $walk1,       shal_run1    ] {ai_run(5);};
	QCPP_STATE(23.0f, G->shal_run1);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(360866, 1, qct::ai_run);
}

// orig_mon_shalrath.qc:63
void shal_attack1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack1, 7);
	// void() shal_attack1     =[      $attack1,       shal_attack2    ] {
	QCPP_STATE(0.0f, G->shal_attack2);
	// sound(self, CHAN_VOICE, "shalrath/attack.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55605, "shalrath/attack.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(360874, 5, qct::sound);
	// ai_face();
	QCPP_CALL(360875, 0, qct::ai_face);
	// };
}

// orig_mon_shalrath.qc:67
void shal_attack2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack2, 2);
	// void() shal_attack2     =[      $attack2,       shal_attack3    ] {ai_face();};
	QCPP_STATE(1.0f, G->shal_attack3);
	QCPP_CALL(360878, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:68
void shal_attack3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack3, 2);
	// void() shal_attack3     =[      $attack3,       shal_attack4    ] {ai_face();};
	QCPP_STATE(2.0f, G->shal_attack4);
	QCPP_CALL(360881, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:69
void shal_attack4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack4, 2);
	// void() shal_attack4     =[      $attack4,       shal_attack5    ] {ai_face();};
	QCPP_STATE(3.0f, G->shal_attack5);
	QCPP_CALL(360884, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:70
void shal_attack5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack5, 2);
	// void() shal_attack5     =[      $attack5,       shal_attack6    ] {ai_face();};
	QCPP_STATE(4.0f, G->shal_attack6);
	QCPP_CALL(360887, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:71
void shal_attack6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack6, 2);
	// void() shal_attack6     =[      $attack6,       shal_attack7    ] {ai_face();};
	QCPP_STATE(5.0f, G->shal_attack7);
	QCPP_CALL(360890, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:72
void shal_attack7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack7, 2);
	// void() shal_attack7     =[      $attack7,       shal_attack8    ] {ai_face();};
	QCPP_STATE(6.0f, G->shal_attack8);
	QCPP_CALL(360893, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:73
void shal_attack8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack8, 2);
	// void() shal_attack8     =[      $attack8,       shal_attack9    ] {ai_face();};
	QCPP_STATE(7.0f, G->shal_attack9);
	QCPP_CALL(360896, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:74
void shal_attack9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack9, 2);
	// void() shal_attack9     =[      $attack9,       shal_attack10   ] {ShalMissile();};
	QCPP_STATE(8.0f, G->shal_attack10);
	QCPP_CALL(360899, 0, qct::ShalMissile);
}

// orig_mon_shalrath.qc:75
void shal_attack10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack10, 2);
	// void() shal_attack10    =[      $attack10,      shal_attack11   ] {ai_face();};
	QCPP_STATE(9.0f, G->shal_attack11);
	QCPP_CALL(360902, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:76
void shal_attack11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_attack11, 2);
	// void() shal_attack11    =[      $attack11,      shal_run1   ] {};
	QCPP_STATE(10.0f, G->shal_run1);
}

// orig_mon_shalrath.qc:81
void shal_shove1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_shove1, 7);
	// void() shal_shove1      =[      $shove1,        shal_shove2     ] {
	QCPP_STATE(36.0f, G->shal_shove2);
	// sound(self, CHAN_VOICE, "shalrath/attack.wav", 1, ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(55605, "shalrath/attack.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(360912, 5, qct::sound);
	// ai_face();
	QCPP_CALL(360913, 0, qct::ai_face);
	// };
}

// orig_mon_shalrath.qc:85
void shal_shove2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_shove2, 2);
	// void() shal_shove2      =[      $shove2,        shal_shove3     ] {ai_face();};
	QCPP_STATE(37.0f, G->shal_shove3);
	QCPP_CALL(360916, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:86
void shal_shove3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_shove3, 2);
	// void() shal_shove3      =[      $shove3,        shal_shove4     ] {ai_face();};
	QCPP_STATE(38.0f, G->shal_shove4);
	QCPP_CALL(360919, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:87
void shal_shove4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_shove4, 2);
	// void() shal_shove4      =[      $shove4,        shal_shove5     ] {ai_face();};
	QCPP_STATE(39.0f, G->shal_shove5);
	QCPP_CALL(360922, 0, qct::ai_face);
}

// orig_mon_shalrath.qc:88
void shal_shove5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_shove5, 2);
	// void() shal_shove5      =[      $shove5,        shal_shove6     ] {VR_EnemyShove_Hit();};
	QCPP_STATE(40.0f, G->shal_shove6);
	QCPP_CALL(360925, 0, qct::VR_EnemyShove_Hit);
}

// orig_mon_shalrath.qc:89
void shal_shove6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_shove6, 2);
	// void() shal_shove6      =[      $shove6,        shal_shove7     ] {};
	QCPP_STATE(41.0f, G->shal_shove7);
}

// orig_mon_shalrath.qc:90
void shal_shove7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_shove7, 2);
	// void() shal_shove7      =[      $shove7,        shal_run1       ] {};
	QCPP_STATE(42.0f, G->shal_run1);
}

// orig_mon_shalrath.qc:92
void shal_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_pain1, 2);
	// void() shal_pain1       =[      $pain1, shal_pain2      ] {};
	QCPP_STATE(11.0f, G->shal_pain2);
}

// orig_mon_shalrath.qc:93
void shal_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_pain2, 2);
	// void() shal_pain2       =[      $pain2, shal_pain3      ] {};
	QCPP_STATE(12.0f, G->shal_pain3);
}

// orig_mon_shalrath.qc:94
void shal_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_pain3, 2);
	// void() shal_pain3       =[      $pain3, shal_pain4      ] {};
	QCPP_STATE(13.0f, G->shal_pain4);
}

// orig_mon_shalrath.qc:95
void shal_pain4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_pain4, 2);
	// void() shal_pain4       =[      $pain4, shal_pain5      ] {};
	QCPP_STATE(14.0f, G->shal_pain5);
}

// orig_mon_shalrath.qc:96
void shal_pain5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_pain5, 2);
	// void() shal_pain5       =[      $pain5, shal_run1      ] {};
	QCPP_STATE(15.0f, G->shal_run1);
}

// orig_mon_shalrath.qc:98
void shal_death1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_death1, 2);
	// void() shal_death1      =[      $death1,        shal_death2     ] {};
	QCPP_STATE(16.0f, G->shal_death2);
}

// orig_mon_shalrath.qc:99
void shal_death2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_death2, 2);
	// void() shal_death2      =[      $death2,        shal_death3     ] {};
	QCPP_STATE(17.0f, G->shal_death3);
}

// orig_mon_shalrath.qc:100
void shal_death3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_death3, 2);
	// void() shal_death3      =[      $death3,        shal_death4     ] {};
	QCPP_STATE(18.0f, G->shal_death4);
}

// orig_mon_shalrath.qc:101
void shal_death4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_death4, 2);
	// void() shal_death4      =[      $death4,        shal_death5     ] {};
	QCPP_STATE(19.0f, G->shal_death5);
}

// orig_mon_shalrath.qc:102
void shal_death5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_death5, 2);
	// void() shal_death5      =[      $death5,        shal_death6     ] {};
	QCPP_STATE(20.0f, G->shal_death6);
}

// orig_mon_shalrath.qc:103
void shal_death6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_death6, 2);
	// void() shal_death6      =[      $death6,        shal_death7     ] {};
	QCPP_STATE(21.0f, G->shal_death7);
}

// orig_mon_shalrath.qc:104
void shal_death7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shal_death7, 2);
	// void() shal_death7      =[      $death7,        shal_death7    ] {monster_check_remove_corpse();};
	QCPP_STATE(22.0f, G->shal_death7);
	QCPP_CALL(360954, 0, qct::monster_check_remove_corpse);
}

// orig_mon_shalrath.qc:108
void shalrath_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::shalrath_pain, 3);
	const Ent self = game::self ();
	// if(self.pain_finished > time)
	if (self->pain_finished > G->time)
	{
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "shalrath/pain.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55609, "shalrath/pain.wav"), 1.0f, G->TRUE_);
	// shal_pain1();
	qc::shal_pain1();
	// self.pain_finished = time + 3;
	self.set (&qfields::pain_finished, G->time + 3.0f);
	// };
}

// orig_mon_shalrath.qc:118
void shalrath_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::shalrath_die, 3);
	const Ent self = game::self ();
	// if(self.health < -90)
	if (self->health < -90.0f)
	{
		// sound(self, CHAN_VOICE, "player/udeath.wav", 1, ATTN_NORM);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(53745, "player/udeath.wav"), 1.0f, G->TRUE_);
		// ThrowHead ("progs/h_shal.mdl", self.health);
		qc::ThrowHead(QSTR(53715, "progs/h_shal.mdl"), self->health);
		// ThrowGib("progs/gib1.mdl", self.health);
		qc::ThrowGib(QSTR(53702, "progs/gib1.mdl"), self->health);
		// ThrowGib("progs/gib2.mdl", self.health);
		qc::ThrowGib(QSTR(53703, "progs/gib2.mdl"), self->health);
		// ThrowGib("progs/gib3.mdl", self.health);
		qc::ThrowGib(QSTR(53704, "progs/gib3.mdl"), self->health);
		// return;
		return;
	}
	// sound(self, CHAN_VOICE, "shalrath/death.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55607, "shalrath/death.wav"), 1.0f, G->TRUE_);
	// shal_death1();
	qc::shal_death1();
	// self.solid = SOLID_NOT;
	self.set (&qfields::solid, 0.0f);
	// };
}

// orig_mon_shalrath.qc:144
void ShalMissile ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShalMissile, 3);
	const Ent self = game::self ();
	float dist, flytime, t0;
	int missile;
	glm::vec3 dir, v0;
	// if(!VR_AI_ShotReady(self.origin + '0 0 10')) { return; }
	t0 = qc::VR_AI_ShotReady(self->origin + glm::vec3(0.0f, 0.0f, 10.0f));
	if (!QI(t0))
	{
		return;
	}
	// dir = normalize((VR_AI_Origin(self.enemy) + '0 0 10') - self.origin);
	v0 = qc::VR_AI_Origin(QI(self->enemy.bits ())) + glm::vec3(0.0f, 0.0f, 10.0f);
	dir = qbi::normalize(v0 - self->origin);
	// dist = vlen(VR_AI_Origin(self.enemy) - self.origin);
	QSETV(OFS_RETURN, qc::VR_AI_Origin(QI(self->enemy.bits ())));
	dist = qbi::vlen(QV(OFS_RETURN) - self->origin);
	// flytime = dist * 0.002;
	flytime = dist * 0.00200000009f;
	// if(flytime < 0.1)
	if (flytime < 0.100000001f)
	{
		// flytime = 0.1;
		flytime = 0.100000001f;
	}
	// self.effects = self.effects | EF_MUZZLEFLASH;
	self.set (&qfields::effects, (float)((int)self->effects | (int)G->VR_ATT_DAGGER_));
	// sound(self, CHAN_WEAPON, "shalrath/attack2.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55606, "shalrath/attack2.wav"), 1.0f, G->TRUE_);
	// missile = spawn();
	missile = QBUILTINI(qb::spawn);
	// missile.owner = self;
	Ent (missile).set (&qfields::owner, G->self);
	// VR_AI_Tag(missile);
	qc::VR_AI_Tag(missile);
	// missile.solid = SOLID_BBOX;
	Ent (missile).set (&qfields::solid, G->VR_ATT_DAGGER_);
	// missile.movetype = MOVETYPE_FLYMISSILE;
	Ent (missile).set (&qfields::movetype, G->QVR_HS_RIGHT_UPPER_HOLSTER_);
	// setmodel(missile, "progs/v_spike.mdl");
	QBUILTIN(qb::setmodel, missile, QSTR(55604, "progs/v_spike.mdl"));
	// setsize(missile, '0 0 0', '0 0 0');
	QBUILTIN(qb::setsize, missile, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0.0f, 0.0f, 0.0f));
	// missile.origin = self.origin + '0 0 10';
	Ent (missile).set (&qfields::origin, self->origin + glm::vec3(0.0f, 0.0f, 10.0f));
	// missile.velocity = dir * 400;
	Ent (missile).set (&qfields::velocity, dir * 400.0f);
	// missile.avelocity = '300 300 300';
	Ent (missile).set (&qfields::avelocity, glm::vec3(300.0f, 300.0f, 300.0f));
	// missile.nextthink = flytime + time;
	Ent (missile).set (&qfields::nextthink, flytime + G->time);
	// missile.think = ShalHome;
	Ent (missile).set (&qfields::think, G->ShalHome);
	// if(MG3_Campaign())
	t0 = qc::MG3_Campaign() != 0.0f;
	if (QI(t0))
	{
		// missile.classname = "shal_missile"; // (Dawn of the Machine's balls keep apart: MG3_ShalSteer)
		Ent (missile).set (&qfields::classname, game::Str (QSTR(62028, "shal_missile")));
	}
	// missile.enemy = self.enemy;
	Ent (missile).set (&qfields::enemy, self->enemy);
	// missile.touch = ShalMissileTouch;
	Ent (missile).set (&qfields::touch, G->ShalMissileTouch);
	// };
}

// orig_mon_shalrath.qc:181
void ShalHome ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShalHome, 4);
	const Ent self = game::self ();
	int t0;
	glm::vec3 dir, vtemp;
	// vtemp = VR_AI_HomePoint(self.enemy.origin + '0 0 10');
	vtemp = qc::VR_AI_HomePoint(E(self->enemy)->origin + glm::vec3(0.0f, 0.0f, 10.0f));
	// if(self.enemy.health < 1)
	if (E(self->enemy)->health < 1.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// dir = normalize(vtemp - self.origin);
	dir = qbi::normalize(vtemp - self->origin);
	// if(MG3_ShalSteer(dir))
	t0 = QI(qc::MG3_ShalSteer(dir) != 0.0f);
	if (t0)
	{
		// return; // QVR: Dawn of the Machine's (vr_mg3_bn.qc)
		return;
	}
	// if(skill == 3)
	if (G->skill == 3.0f)
	{
		// self.velocity = dir * 350;
		self.set (&qfields::velocity, dir * 350.0f);
		// else
		// self.velocity = dir * 250;
	}
	else
	{
		self.set (&qfields::velocity, dir * 250.0f);
		// self.nextthink = time + 0.2;
	}
	self.set (&qfields::nextthink, G->time + 0.200000003f);
	// self.think = ShalHome;
	self.set (&qfields::think, G->ShalHome);
	// };
}

// orig_mon_shalrath.qc:201
void ShalMissileTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::ShalMissileTouch, 3);
	// if(other == self.owner)
	if (G->other == E(G->self)->owner)
	{
		// return;        // don't explode on owner
		return;
	}
	// VR_Proj_Begin(QVR_PROJ_BLAST, 0); // VR: every projectile's hit (weapons.qc VR_Proj_Begin)
	qc::VR_Proj_Begin(G->QVR_HS_LEFT_SHOULDER_HOLSTER_, 0.0f);
	// if(other.classname == "monster_zombie")
	if (QCPP_SEQ(E(G->other)->classname, QSTR(53635, "monster_zombie")))
	{
		// T_Damage(other, self, self, 110);
		qc::T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), 110.0f);
	}
	// T_RadiusDamage(self, self.owner, 40, world);
	qc::T_RadiusDamage(G->self.ofs (), QI(E(G->self)->owner.bits ()), 40.0f, G->world.ofs ());
	// sound(self, CHAN_WEAPON, "weapons/r_exp3.wav", 1, ATTN_NORM);
	qc::sound(G->self.ofs (), G->TRUE_, QSTR(55486, "weapons/r_exp3.wav"), 1.0f, G->TRUE_);
	// WriteByte(MSG_BROADCAST, SVC_TEMPENTITY);
	qc::WriteByte(G->cVR_OffHand, G->SVC_TEMPENTITY_);
	// WriteByte(MSG_BROADCAST, TE_EXPLOSION);
	qc::WriteByte(G->cVR_OffHand, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// WriteVec3(MSG_BROADCAST, self.origin);
	QBUILTIN(qb::WriteVec3, G->cVR_OffHand, E(G->self)->origin);
	// self.velocity = '0 0 0';
	game::self ().set (&qfields::velocity, glm::vec3(0.0f, 0.0f, 0.0f));
	// self.touch = SUB_Null;
	game::self ().set (&qfields::touch, G->SUB_Null);
	// setmodel(self, "progs/s_explod.spr");
	QBUILTIN(qb::setmodel, G->self, QSTR(57005, "progs/s_explod.spr"));
	// self.solid = SOLID_NOT;
	game::self ().set (&qfields::solid, 0.0f);
	// s_explode1();
	qc::s_explode1();
	// };
}

/*QUAKED monster_shalrath (1 0 0) (-32 -32 -24) (32 32 48) Ambush
*/
// orig_mon_shalrath.qc:227
void monster_shalrath ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::monster_shalrath, 1);
	const Ent self = game::self ();
	float t1 = F(86274); // (read before written on a path: the VM's slot)
	float t0;
	// if(VR_SF_SpawnInhibited()) return;
	t0 = qc::VR_SF_SpawnInhibited() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if(deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model2("progs/shalrath.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55477, "progs/shalrath.mdl"));
	// precache_model2("progs/h_shal.mdl");
	QBUILTIN(qb::precache_model2, QSTR(53715, "progs/h_shal.mdl"));
	// precache_model2("progs/v_spike.mdl");
	QBUILTIN(qb::precache_model2, QSTR(55604, "progs/v_spike.mdl"));
	// precache_sound2("shalrath/attack.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55605, "shalrath/attack.wav"));
	// precache_sound2("shalrath/attack2.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55606, "shalrath/attack2.wav"));
	// precache_sound2("shalrath/death.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55607, "shalrath/death.wav"));
	// precache_sound2("shalrath/idle.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55608, "shalrath/idle.wav"));
	// precache_sound2("shalrath/pain.wav");
	QBUILTIN(qb::precache_sound2, QSTR(55609, "shalrath/pain.wav"));
	// precache_sound2("shalrath/sight.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53654, "shalrath/sight.wav"));
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN_MULTIPLE)) && !self.cnt){
	t0 = !qc::VR_OtherFlags();
	if (QI(t0))
	{
		t1 = (float)((int)self->spawnflags & (int)G->FL_FORCEGRABBABLE_);
	}
	if ((t0 && t1) && !self->cnt)
	{
		// self.cnt = -1;
		self.set (&qfields::cnt, -1.0f);
	}
	// self.health = 400;
	self.set (&qfields::health, 400.0f);
	// self.th_stand = shal_stand;
	self.set (&qfields::th_stand, G->shal_stand);
	// self.th_walk = shal_walk1;
	self.set (&qfields::th_walk, G->shal_walk1);
	// self.th_run = shal_run1;
	self.set (&qfields::th_run, G->shal_run1);
	// self.th_die = shalrath_die;
	self.set (&qfields::th_die, G->shalrath_die);
	// self.th_pain = shalrath_pain;
	self.set (&qfields::th_pain, G->shalrath_pain);
	// self.th_missile = shal_attack1;
	self.set (&qfields::th_missile, G->shal_attack1);
	// self.th_vrshove = shal_shove1; // (VR: up close, vr_enemyshove.qc)
	self.set (&qfields::th_vrshove, G->shal_shove1);
	// monster_add_to_counter();
	qc::monster_add_to_counter();
	// if((!VR_OtherFlags() && (self.spawnflags & SPAWNFLAG_TRIGGER_SPAWN)))
	if (!qc::VR_OtherFlags() && (float)((int)self->spawnflags & (int)G->QVR_VRBITS0_HANDSTRACKED_))
	{
		// self.use = shalrath_start;
		self.set (&qfields::use, G->shalrath_start);
		// return;
		return;
	}
	// self.solid = SOLID_SLIDEBOX;
	self.set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// self.movetype = MOVETYPE_STEP;
	self.set (&qfields::movetype, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
	// setmodel(self, "progs/shalrath.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55477, "progs/shalrath.mdl"));
	// setsize(self, VEC_HULL2_MIN, VEC_HULL2_MAX);
	QBUILTIN(qb::setsize, G->self, G->VEC_HULL2_MIN_, G->VEC_HULL2_MAX_);
	// walkmonster_start();
	qc::walkmonster_start();
	// };
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void shal_stand ()
{
	float *const qg = qcvm->globals;
	qc::shal_stand ();
	QCPP_DONEG();
}
void shal_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk1 ();
	QCPP_DONEG();
}
void shal_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk2 ();
	QCPP_DONEG();
}
void shal_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk3 ();
	QCPP_DONEG();
}
void shal_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk4 ();
	QCPP_DONEG();
}
void shal_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk5 ();
	QCPP_DONEG();
}
void shal_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk6 ();
	QCPP_DONEG();
}
void shal_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk7 ();
	QCPP_DONEG();
}
void shal_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk8 ();
	QCPP_DONEG();
}
void shal_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk9 ();
	QCPP_DONEG();
}
void shal_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk10 ();
	QCPP_DONEG();
}
void shal_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk11 ();
	QCPP_DONEG();
}
void shal_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::shal_walk12 ();
	QCPP_DONEG();
}
void shal_run1 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run1 ();
	QCPP_DONEG();
}
void shal_run2 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run2 ();
	QCPP_DONEG();
}
void shal_run3 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run3 ();
	QCPP_DONEG();
}
void shal_run4 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run4 ();
	QCPP_DONEG();
}
void shal_run5 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run5 ();
	QCPP_DONEG();
}
void shal_run6 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run6 ();
	QCPP_DONEG();
}
void shal_run7 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run7 ();
	QCPP_DONEG();
}
void shal_run8 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run8 ();
	QCPP_DONEG();
}
void shal_run9 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run9 ();
	QCPP_DONEG();
}
void shal_run10 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run10 ();
	QCPP_DONEG();
}
void shal_run11 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run11 ();
	QCPP_DONEG();
}
void shal_run12 ()
{
	float *const qg = qcvm->globals;
	qc::shal_run12 ();
	QCPP_DONEG();
}
void shal_attack1 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack1 ();
	QCPP_DONEG();
}
void shal_attack2 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack2 ();
	QCPP_DONEG();
}
void shal_attack3 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack3 ();
	QCPP_DONEG();
}
void shal_attack4 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack4 ();
	QCPP_DONEG();
}
void shal_attack5 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack5 ();
	QCPP_DONEG();
}
void shal_attack6 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack6 ();
	QCPP_DONEG();
}
void shal_attack7 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack7 ();
	QCPP_DONEG();
}
void shal_attack8 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack8 ();
	QCPP_DONEG();
}
void shal_attack9 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack9 ();
	QCPP_DONEG();
}
void shal_attack10 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack10 ();
	QCPP_DONEG();
}
void shal_attack11 ()
{
	float *const qg = qcvm->globals;
	qc::shal_attack11 ();
	QCPP_DONEG();
}
void shal_shove1 ()
{
	float *const qg = qcvm->globals;
	qc::shal_shove1 ();
	QCPP_DONEG();
}
void shal_shove2 ()
{
	float *const qg = qcvm->globals;
	qc::shal_shove2 ();
	QCPP_DONEG();
}
void shal_shove3 ()
{
	float *const qg = qcvm->globals;
	qc::shal_shove3 ();
	QCPP_DONEG();
}
void shal_shove4 ()
{
	float *const qg = qcvm->globals;
	qc::shal_shove4 ();
	QCPP_DONEG();
}
void shal_shove5 ()
{
	float *const qg = qcvm->globals;
	qc::shal_shove5 ();
	QCPP_DONEG();
}
void shal_shove6 ()
{
	float *const qg = qcvm->globals;
	qc::shal_shove6 ();
	QCPP_DONEG();
}
void shal_shove7 ()
{
	float *const qg = qcvm->globals;
	qc::shal_shove7 ();
	QCPP_DONEG();
}
void shal_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::shal_pain1 ();
	QCPP_DONEG();
}
void shal_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::shal_pain2 ();
	QCPP_DONEG();
}
void shal_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::shal_pain3 ();
	QCPP_DONEG();
}
void shal_pain4 ()
{
	float *const qg = qcvm->globals;
	qc::shal_pain4 ();
	QCPP_DONEG();
}
void shal_pain5 ()
{
	float *const qg = qcvm->globals;
	qc::shal_pain5 ();
	QCPP_DONEG();
}
void shal_death1 ()
{
	float *const qg = qcvm->globals;
	qc::shal_death1 ();
	QCPP_DONEG();
}
void shal_death2 ()
{
	float *const qg = qcvm->globals;
	qc::shal_death2 ();
	QCPP_DONEG();
}
void shal_death3 ()
{
	float *const qg = qcvm->globals;
	qc::shal_death3 ();
	QCPP_DONEG();
}
void shal_death4 ()
{
	float *const qg = qcvm->globals;
	qc::shal_death4 ();
	QCPP_DONEG();
}
void shal_death5 ()
{
	float *const qg = qcvm->globals;
	qc::shal_death5 ();
	QCPP_DONEG();
}
void shal_death6 ()
{
	float *const qg = qcvm->globals;
	qc::shal_death6 ();
	QCPP_DONEG();
}
void shal_death7 ()
{
	float *const qg = qcvm->globals;
	qc::shal_death7 ();
	QCPP_DONEG();
}
void shalrath_pain ()
{
	float *const qg = qcvm->globals;
	qc::shalrath_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void shalrath_die ()
{
	float *const qg = qcvm->globals;
	qc::shalrath_die ();
	QCPP_DONEG();
}
void ShalMissile ()
{
	float *const qg = qcvm->globals;
	qc::ShalMissile ();
	QCPP_DONEG();
}
void ShalHome ()
{
	float *const qg = qcvm->globals;
	qc::ShalHome ();
	QCPP_DONEG();
}
void ShalMissileTouch ()
{
	float *const qg = qcvm->globals;
	qc::ShalMissileTouch ();
	QCPP_DONEG();
}
void monster_shalrath ()
{
	float *const qg = qcvm->globals;
	qc::monster_shalrath ();
	QCPP_DONEG();
}
} // namespace qct
