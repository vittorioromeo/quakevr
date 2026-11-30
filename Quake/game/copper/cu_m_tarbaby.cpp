// cu_m_tarbaby.cpp -- the game code of QuakeC's copper/cu_m_tarbaby.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_tarbaby.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_tarbaby.h"
#include "game_fields.h"
#include "game_ent.h"

namespace
{
namespace g
{
} // namespace g
namespace fld
{
constexpr int velocity_z = 18;
} // namespace fld
namespace qb
{
constexpr int checkbottom = 35;
constexpr int makevectors = 2;
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model2 = 51;
constexpr int precache_sound2 = 52;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_tbaby_idle = 23864;
constexpr int cu_tbaby_stand1 = 23865;
constexpr int cu_tbaby_hang1 = 23866;
constexpr int cu_tbaby_walk1 = 23867;
constexpr int cu_tbaby_walk2 = 23868;
constexpr int cu_tbaby_walk3 = 23869;
constexpr int cu_tbaby_walk4 = 23870;
constexpr int cu_tbaby_walk5 = 23871;
constexpr int cu_tbaby_walk6 = 23872;
constexpr int cu_tbaby_walk7 = 23873;
constexpr int cu_tbaby_walk8 = 23874;
constexpr int cu_tbaby_walk9 = 23875;
constexpr int cu_tbaby_walk10 = 23876;
constexpr int cu_tbaby_walk11 = 23877;
constexpr int cu_tbaby_walk12 = 23878;
constexpr int cu_tbaby_walk13 = 23879;
constexpr int cu_tbaby_walk14 = 23880;
constexpr int cu_tbaby_walk15 = 23881;
constexpr int cu_tbaby_walk16 = 23882;
constexpr int cu_tbaby_walk17 = 23883;
constexpr int cu_tbaby_walk18 = 23884;
constexpr int cu_tbaby_walk19 = 23885;
constexpr int cu_tbaby_walk20 = 23886;
constexpr int cu_tbaby_walk21 = 23887;
constexpr int cu_tbaby_walk22 = 23888;
constexpr int cu_tbaby_walk23 = 23889;
constexpr int cu_tbaby_walk24 = 23890;
constexpr int cu_tbaby_walk25 = 23891;
constexpr int cu_tbaby_run1 = 23892;
constexpr int cu_tbaby_run2 = 23893;
constexpr int cu_tbaby_run3 = 23894;
constexpr int cu_tbaby_run4 = 23895;
constexpr int cu_tbaby_run5 = 23896;
constexpr int cu_tbaby_run6 = 23897;
constexpr int cu_tbaby_run7 = 23898;
constexpr int cu_tbaby_run8 = 23899;
constexpr int cu_tbaby_run9 = 23900;
constexpr int cu_tbaby_run10 = 23901;
constexpr int cu_tbaby_run11 = 23902;
constexpr int cu_tbaby_run12 = 23903;
constexpr int cu_tbaby_run13 = 23904;
constexpr int cu_tbaby_run14 = 23905;
constexpr int cu_tbaby_run15 = 23906;
constexpr int cu_tbaby_run16 = 23907;
constexpr int cu_tbaby_run17 = 23908;
constexpr int cu_tbaby_run18 = 23909;
constexpr int cu_tbaby_run19 = 23910;
constexpr int cu_tbaby_run20 = 23911;
constexpr int cu_tbaby_run21 = 23912;
constexpr int cu_tbaby_run22 = 23913;
constexpr int cu_tbaby_run23 = 23914;
constexpr int cu_tbaby_run24 = 23915;
constexpr int cu_tbaby_run25 = 23916;
constexpr int cu_tar_visible = 23917;
constexpr int cu_Tar_Max = 23918;
constexpr int cu_Tar_Forget = 23919;
constexpr int cu_Tar_JumpTouchGround = 23920;
constexpr int cu_Tar_JumpTouch = 23921;
constexpr int cu_tbaby_fly1 = 23922;
constexpr int cu_tbaby_fly2 = 23923;
constexpr int cu_tbaby_fly3 = 23924;
constexpr int cu_tbaby_fly4 = 23925;
constexpr int cu_tbaby_jump1 = 23926;
constexpr int cu_tbaby_jump2 = 23927;
constexpr int cu_tbaby_jump3 = 23928;
constexpr int cu_tbaby_jump4 = 23929;
constexpr int cu_tbaby_jump5 = 23930;
constexpr int cu_tbaby_jump6 = 23931;
constexpr int cu_tbaby_pain = 23932;
constexpr int cu_tbaby_die1 = 23933;
constexpr int cu_tbaby_die2 = 23934;
constexpr int cu_tbaby_check_attack = 23935;
constexpr int cu_monster_tarbaby_spawn = 23936;
constexpr int cu_monster_tarbaby_spawner = 23937;
constexpr int cu_monster_tarbaby = 23938;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_m_tarbaby.qc:34
void cu_tbaby_idle ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_idle, 1);
	bool t0;
	// if (random() < 0.4)
	t0 = qbi::random() < 0.400000006f;
	if (t0)
	{
		// sound (self, cu_CHAN_BODY, "blob/idle.wav", 1, cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->QVR_HS_RIGHT_SHOULDER_HOLSTER_, QSTR(76081, "blob/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// }
}

// copper/cu_m_tarbaby.qc:39
void cu_tbaby_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_stand1, 2);
	// void() cu_tbaby_stand1 =[ $walk1,  cu_tbaby_stand1] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_tbaby_stand1);
	QCPP_CALL(822808, 0, qct::cu_ai_stand);
}

// copper/cu_m_tarbaby.qc:41
void cu_tbaby_hang1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_hang1, 2);
	// void() cu_tbaby_hang1 =[ $walk1,  cu_tbaby_hang1 ] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_tbaby_hang1);
	QCPP_CALL(822811, 0, qct::cu_ai_stand);
}

// copper/cu_m_tarbaby.qc:43
void cu_tbaby_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk1, 2);
	// void() cu_tbaby_walk1 =[ $walk1,  cu_tbaby_walk2 ] {cu_ai_turn();}
	QCPP_STATE(0.0f, G->cu_tbaby_walk2);
	QCPP_CALL(822814, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:44
void cu_tbaby_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk2, 2);
	// void() cu_tbaby_walk2 =[ $walk2,  cu_tbaby_walk3 ] {cu_ai_turn();}
	QCPP_STATE(1.0f, G->cu_tbaby_walk3);
	QCPP_CALL(822817, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:45
void cu_tbaby_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk3, 2);
	// void() cu_tbaby_walk3 =[ $walk3,  cu_tbaby_walk4 ] {cu_ai_turn();}
	QCPP_STATE(2.0f, G->cu_tbaby_walk4);
	QCPP_CALL(822820, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:46
void cu_tbaby_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk4, 2);
	// void() cu_tbaby_walk4 =[ $walk4,  cu_tbaby_walk5 ] {cu_ai_turn();}
	QCPP_STATE(3.0f, G->cu_tbaby_walk5);
	QCPP_CALL(822823, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:47
void cu_tbaby_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk5, 2);
	// void() cu_tbaby_walk5 =[ $walk5,  cu_tbaby_walk6 ] {cu_ai_turn();}
	QCPP_STATE(4.0f, G->cu_tbaby_walk6);
	QCPP_CALL(822826, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:48
void cu_tbaby_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk6, 3);
	// void() cu_tbaby_walk6 =[ $walk6,  cu_tbaby_walk7 ] {cu_ai_walk(1);}
	QCPP_STATE(5.0f, G->cu_tbaby_walk7);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822830, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:49
void cu_tbaby_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk7, 3);
	// void() cu_tbaby_walk7 =[ $walk7,  cu_tbaby_walk8 ] {cu_ai_walk(1);}
	QCPP_STATE(6.0f, G->cu_tbaby_walk8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822834, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:50
void cu_tbaby_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk8, 3);
	// void() cu_tbaby_walk8 =[ $walk8,  cu_tbaby_walk9 ] {cu_ai_walk(1.5);}
	QCPP_STATE(7.0f, G->cu_tbaby_walk9);
	F(OFS_PARM0) = 1.5f;
	QCPP_CALL(822838, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:51
void cu_tbaby_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk9, 3);
	// void() cu_tbaby_walk9 =[ $walk9,  cu_tbaby_walk10] {cu_ai_walk(2.5);}
	QCPP_STATE(8.0f, G->cu_tbaby_walk10);
	F(OFS_PARM0) = 2.5f;
	QCPP_CALL(822842, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:52
void cu_tbaby_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk10, 3);
	// void() cu_tbaby_walk10 =[ $walk10, cu_tbaby_walk11] {cu_ai_walk(2);}
	QCPP_STATE(9.0f, G->cu_tbaby_walk11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(822846, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:53
void cu_tbaby_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk11, 3);
	// void() cu_tbaby_walk11 =[ $walk11, cu_tbaby_walk12] {cu_ai_walk(4);}
	QCPP_STATE(10.0f, G->cu_tbaby_walk12);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(822850, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:54
void cu_tbaby_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk12, 3);
	// void() cu_tbaby_walk12 =[ $walk12, cu_tbaby_walk13] {cu_ai_walk(6);}
	QCPP_STATE(11.0f, G->cu_tbaby_walk13);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(822854, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:55
void cu_tbaby_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk13, 3);
	// void() cu_tbaby_walk13 =[ $walk13, cu_tbaby_walk14] {cu_ai_walk(7);}
	QCPP_STATE(12.0f, G->cu_tbaby_walk14);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(822858, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:56
void cu_tbaby_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk14, 3);
	// void() cu_tbaby_walk14 =[ $walk14, cu_tbaby_walk15] {cu_ai_walk(6);cu_tbaby_idle();}
	QCPP_STATE(13.0f, G->cu_tbaby_walk15);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(822862, 1, qct::cu_ai_walk);
	QCPP_CALL(822863, 0, qct::cu_tbaby_idle);
}

// copper/cu_m_tarbaby.qc:57
void cu_tbaby_walk15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk15, 3);
	// void() cu_tbaby_walk15 =[ $walk15, cu_tbaby_walk16] {cu_ai_walk(5);}
	QCPP_STATE(14.0f, G->cu_tbaby_walk16);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(822867, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:58
void cu_tbaby_walk16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk16, 2);
	// void() cu_tbaby_walk16 =[ $walk16, cu_tbaby_walk17] {cu_ai_turn();}
	QCPP_STATE(15.0f, G->cu_tbaby_walk17);
	QCPP_CALL(822870, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:59
void cu_tbaby_walk17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk17, 2);
	// void() cu_tbaby_walk17 =[ $walk17, cu_tbaby_walk18] {cu_ai_turn();}
	QCPP_STATE(16.0f, G->cu_tbaby_walk18);
	QCPP_CALL(822873, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:60
void cu_tbaby_walk18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk18, 2);
	// void() cu_tbaby_walk18 =[ $walk18, cu_tbaby_walk19] {cu_ai_turn();}
	QCPP_STATE(17.0f, G->cu_tbaby_walk19);
	QCPP_CALL(822876, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:61
void cu_tbaby_walk19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk19, 2);
	// void() cu_tbaby_walk19 =[ $walk19, cu_tbaby_walk20] {cu_ai_turn();}
	QCPP_STATE(18.0f, G->cu_tbaby_walk20);
	QCPP_CALL(822879, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:62
void cu_tbaby_walk20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk20, 2);
	// void() cu_tbaby_walk20 =[ $walk20, cu_tbaby_walk21] {cu_ai_turn();}
	QCPP_STATE(19.0f, G->cu_tbaby_walk21);
	QCPP_CALL(822882, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:63
void cu_tbaby_walk21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk21, 2);
	// void() cu_tbaby_walk21 =[ $walk21, cu_tbaby_walk22] {cu_ai_turn();}
	QCPP_STATE(20.0f, G->cu_tbaby_walk22);
	QCPP_CALL(822885, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:64
void cu_tbaby_walk22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk22, 2);
	// void() cu_tbaby_walk22 =[ $walk22, cu_tbaby_walk23] {cu_ai_turn();}
	QCPP_STATE(21.0f, G->cu_tbaby_walk23);
	QCPP_CALL(822888, 0, qct::cu_ai_turn);
}

// copper/cu_m_tarbaby.qc:65
void cu_tbaby_walk23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk23, 3);
	// void() cu_tbaby_walk23 =[ $walk23, cu_tbaby_walk24] {cu_ai_walk(3);}
	QCPP_STATE(22.0f, G->cu_tbaby_walk24);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(822892, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:66
void cu_tbaby_walk24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk24, 3);
	// void() cu_tbaby_walk24 =[ $walk24, cu_tbaby_walk25] {cu_ai_walk(1);}
	QCPP_STATE(23.0f, G->cu_tbaby_walk25);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822896, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:67
void cu_tbaby_walk25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_walk25, 3);
	// void() cu_tbaby_walk25 =[ $walk25, cu_tbaby_walk1 ] {cu_ai_walk(1);}
	QCPP_STATE(24.0f, G->cu_tbaby_walk1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822900, 1, qct::cu_ai_walk);
}

// copper/cu_m_tarbaby.qc:69
void cu_tbaby_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run1, 2);
	// void() cu_tbaby_run1 =[ $run1,  cu_tbaby_run2 ] {
	QCPP_STATE(25.0f, G->cu_tbaby_run2);
	// cu_ai_face();
	qc::cu_ai_face();
	// cu_Tar_Forget();
	qc::cu_Tar_Forget();
	// self.cu_cnt = 0;
	game::self ().set (&qfields::cu_cnt, 0.0f);
	// }
}

// copper/cu_m_tarbaby.qc:74
void cu_tbaby_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run2, 2);
	// void() cu_tbaby_run2 =[ $run2,  cu_tbaby_run3 ] {cu_ai_face();}
	QCPP_STATE(26.0f, G->cu_tbaby_run3);
	QCPP_CALL(822909, 0, qct::cu_ai_face);
}

// copper/cu_m_tarbaby.qc:75
void cu_tbaby_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run3, 2);
	// void() cu_tbaby_run3 =[ $run3,  cu_tbaby_run4 ] {cu_ai_face();}
	QCPP_STATE(27.0f, G->cu_tbaby_run4);
	QCPP_CALL(822912, 0, qct::cu_ai_face);
}

// copper/cu_m_tarbaby.qc:76
void cu_tbaby_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run4, 2);
	// void() cu_tbaby_run4 =[ $run4,  cu_tbaby_run5 ] {cu_ai_face();}
	QCPP_STATE(28.0f, G->cu_tbaby_run5);
	QCPP_CALL(822915, 0, qct::cu_ai_face);
}

// copper/cu_m_tarbaby.qc:77
void cu_tbaby_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run5, 2);
	// void() cu_tbaby_run5 =[ $run5,  cu_tbaby_run6 ] {cu_ai_face();}
	QCPP_STATE(29.0f, G->cu_tbaby_run6);
	QCPP_CALL(822918, 0, qct::cu_ai_face);
}

// copper/cu_m_tarbaby.qc:78
void cu_tbaby_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run6, 2);
	// void() cu_tbaby_run6 =[ $run6,  cu_tbaby_run7 ] {cu_ai_face();}
	QCPP_STATE(30.0f, G->cu_tbaby_run7);
	QCPP_CALL(822921, 0, qct::cu_ai_face);
}

// copper/cu_m_tarbaby.qc:79
void cu_tbaby_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run7, 3);
	// void() cu_tbaby_run7 =[ $run7,  cu_tbaby_run8 ] {cu_ai_run(1);}
	QCPP_STATE(31.0f, G->cu_tbaby_run8);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822925, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:80
void cu_tbaby_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run8, 3);
	// void() cu_tbaby_run8 =[ $run8,  cu_tbaby_run9 ] {cu_ai_run(1);}
	QCPP_STATE(32.0f, G->cu_tbaby_run9);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822929, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:81
void cu_tbaby_run9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run9, 3);
	// void() cu_tbaby_run9 =[ $run9,  cu_tbaby_run10 ] {cu_ai_run(1);}
	QCPP_STATE(33.0f, G->cu_tbaby_run10);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822933, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:82
void cu_tbaby_run10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run10, 3);
	// void() cu_tbaby_run10 =[ $run10,  cu_tbaby_run11 ] {cu_ai_run(2);}
	QCPP_STATE(34.0f, G->cu_tbaby_run11);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(822937, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:83
void cu_tbaby_run11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run11, 3);
	// void() cu_tbaby_run11 =[ $run11,  cu_tbaby_run12 ] {cu_ai_run(2);}
	QCPP_STATE(35.0f, G->cu_tbaby_run12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(822941, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:84
void cu_tbaby_run12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run12, 3);
	// void() cu_tbaby_run12 =[ $run12,  cu_tbaby_run13 ] {cu_ai_run(3);}
	QCPP_STATE(36.0f, G->cu_tbaby_run13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(822945, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:85
void cu_tbaby_run13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run13, 3);
	// void() cu_tbaby_run13 =[ $run13,  cu_tbaby_run14 ] {cu_ai_run(3);}
	QCPP_STATE(37.0f, G->cu_tbaby_run14);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(822949, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:86
void cu_tbaby_run14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run14, 3);
	// void() cu_tbaby_run14 =[ $run14,  cu_tbaby_run15 ] {cu_ai_run(1);}
	QCPP_STATE(38.0f, G->cu_tbaby_run15);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822953, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:87
void cu_tbaby_run15 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run15, 2);
	// void() cu_tbaby_run15 =[ $run15,  cu_tbaby_run16 ] {cu_ai_face();cu_tbaby_idle();}
	QCPP_STATE(39.0f, G->cu_tbaby_run16);
	QCPP_CALL(822956, 0, qct::cu_ai_face);
	QCPP_CALL(822957, 0, qct::cu_tbaby_idle);
}

// copper/cu_m_tarbaby.qc:88
void cu_tbaby_run16 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run16, 2);
	// void() cu_tbaby_run16 =[ $run16,  cu_tbaby_run17 ] {cu_ai_face();}
	QCPP_STATE(40.0f, G->cu_tbaby_run17);
	QCPP_CALL(822960, 0, qct::cu_ai_face);
}

// copper/cu_m_tarbaby.qc:89
void cu_tbaby_run17 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run17, 3);
	// void() cu_tbaby_run17 =[ $run17,  cu_tbaby_run18 ] {cu_ai_run(2);}
	QCPP_STATE(41.0f, G->cu_tbaby_run18);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(822964, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:90
void cu_tbaby_run18 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run18, 3);
	// void() cu_tbaby_run18 =[ $run18,  cu_tbaby_run19 ] {cu_ai_run(4);}
	QCPP_STATE(42.0f, G->cu_tbaby_run19);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(822968, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:91
void cu_tbaby_run19 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run19, 3);
	// void() cu_tbaby_run19 =[ $run19,  cu_tbaby_run20 ] {cu_ai_run(5);}
	QCPP_STATE(43.0f, G->cu_tbaby_run20);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(822972, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:92
void cu_tbaby_run20 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run20, 3);
	// void() cu_tbaby_run20 =[ $run20,  cu_tbaby_run21 ] {cu_ai_run(1);}
	QCPP_STATE(44.0f, G->cu_tbaby_run21);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822976, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:93
void cu_tbaby_run21 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run21, 3);
	// void() cu_tbaby_run21 =[ $run21,  cu_tbaby_run22 ] {cu_ai_run(4);}
	QCPP_STATE(45.0f, G->cu_tbaby_run22);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(822980, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:94
void cu_tbaby_run22 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run22, 3);
	// void() cu_tbaby_run22 =[ $run22,  cu_tbaby_run23 ] {cu_ai_run(2);}
	QCPP_STATE(46.0f, G->cu_tbaby_run23);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(822984, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:95
void cu_tbaby_run23 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run23, 3);
	// void() cu_tbaby_run23 =[ $run23,  cu_tbaby_run24 ] {cu_ai_run(2);}
	QCPP_STATE(47.0f, G->cu_tbaby_run24);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(822988, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:96
void cu_tbaby_run24 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run24, 3);
	// void() cu_tbaby_run24 =[ $run24,  cu_tbaby_run25 ] {cu_ai_run(1);}
	QCPP_STATE(48.0f, G->cu_tbaby_run25);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822992, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:97
void cu_tbaby_run25 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_run25, 3);
	// void() cu_tbaby_run25 =[ $run25,  cu_tbaby_run1 ] {cu_ai_run(1);}
	QCPP_STATE(49.0f, G->cu_tbaby_run1);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(822996, 1, qct::cu_ai_run);
}

// copper/cu_m_tarbaby.qc:103
float cu_tar_visible (int cu_e)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tar_visible, 2);
	float t0;
	bool t1;
	// return (cu_alive(cu_e) && cu_visible(cu_e) && !cu_has_invis(cu_e));
	t0 = qc::cu_alive(cu_e);
	t1 = t0 != 0.0f;
	if (t1)
	{
		F(OFS_RETURN) = qc::cu_visible(cu_e);
	}
	t0 = t0 && F(OFS_RETURN);
	if (QI(t0))
	{
		t1 = !qc::cu_has_invis(cu_e);
	}
	return t0 && t1;
}

// copper/cu_m_tarbaby.qc:108
float cu_Tar_Max ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Tar_Max, 2);
	// if (cu_skill == 0) return 3;
	if (G->cu_skill == 0.0f)
	{
		return 3.0f;
	}
	// if (cu_skill == 3) return 7;
	if (G->cu_skill == 3.0f)
	{
		return 7.0f;
	}
	// return 5;
	return 5.0f;
}

// copper/cu_m_tarbaby.qc:115
void cu_Tar_Forget ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Tar_Forget, 6);
	float t0;
	// self.cu_customflags |= cu_CFL_OMNIVISION; // gain 360 vision in case we fall asleep in a corner
	game::self ().set (&qfields::cu_customflags, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_MAINHAND_RELOADFLICKING_));
	// if (!self.cu_rad_time) // time to be RAD
	if (!QI(E(G->self)->cu_rad_time))
	{
		// self.cu_rad_time = time + 60;
		game::self ().set (&qfields::cu_rad_time, G->time + 60.0f);
	}
	// if (time < self.cu_rad_time)
	if (G->time < E(G->self)->cu_rad_time)
	{
		// return;
		return;
	}
	// if (!cu_tar_visible(self.enemy))
	t0 = qc::cu_tar_visible(QI(E(G->self)->enemy.bits ()));
	if (!QI(t0))
	{
		// if (cu_tar_visible(self.cu_oldenemy))
		t0 = qc::cu_tar_visible(QI(E(G->self)->cu_oldenemy.bits ())) != 0.0f;
		if (QI(t0))
		{
			// self.enemy = self.cu_oldenemy;
			game::self ().set (&qfields::enemy, E(G->self)->cu_oldenemy);
			// else
			// self.enemy = world;
		}
		else
		{
			game::self ().set (&qfields::enemy, G->world);
			// self.cu_oldenemy = world;
		}
		game::self ().set (&qfields::cu_oldenemy, G->world);
	}
	// if (!self.enemy)
	if (!E(G->self)->enemy)
	{
		// self.cu_rad_time = 0; // reset the clock
		game::self ().set (&qfields::cu_rad_time, 0.0f);
		// cu_ai_stand();
		qc::cu_ai_stand();
	}
	// }
}

// copper/cu_m_tarbaby.qc:149
void cu_Tar_JumpTouchGround ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Tar_JumpTouchGround, 2);
	const Ent self = game::self ();
	float t0;
	int t1 = I(87872); // (read before written on a path: the VM's slot)
	// if (!checkbottom(self))
	t0 = QBUILTINF(qb::checkbottom, G->self);
	if (!QI(t0))
	{
		// if (self.flags & cu_FL_ONGROUND)
		if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
		{
			// self.think = cu_tbaby_jump1;
			self.set (&qfields::think, G->cu_tbaby_jump1);
			// self.nextthink = time + 0.1;
			self.set (&qfields::nextthink, G->time + 0.100000001f);
		}
		// return; // not on ground yet
		return;
	}
	// self.touch = cu_SUB_Null;
	self.set (&qfields::touch, G->cu_SUB_Null);
	// if (self.cu_cnt > cu_Tar_Max() && (!cu_tar_visible(self.enemy)))
	t0 = self->cu_cnt;
	t0 = t0 > qc::cu_Tar_Max();
	if (QI(t0))
	{
		t1 = QI(!qc::cu_tar_visible(QI(self->enemy.bits ())));
	}
	if (t0 && QF(t1))
	{
		// self.think = cu_tbaby_run1;
		self.set (&qfields::think, G->cu_tbaby_run1);
		// self.cu_cnt = 0;
		self.set (&qfields::cu_cnt, 0.0f);
		// if (cu_skill < 3) cu_ai_attack_finished(1);
		if (G->cu_skill < 3.0f)
		{
			qc::cu_ai_attack_finished(1.0f);
		}
		// else
		// self.think = cu_tbaby_jump1;
	}
	else
	{
		self.set (&qfields::think, G->cu_tbaby_jump1);
		// self.nextthink = time + 0.1;
	}
	self.set (&qfields::nextthink, G->time + 0.100000001f);
	// }
}

// copper/cu_m_tarbaby.qc:177
void cu_Tar_JumpTouch ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_Tar_JumpTouch, 3);
	float cu_ldmg, t0, t1;
	// if (other.takedamage &&
	t0 = E(G->other)->takedamage;
	t1 = t0 != 0.0f;
	if (QI(t1))
	{
		// other.classname != self.classname)
		t1 = QCPP_SNE(E(G->other)->classname, E(G->self)->classname);
	}
	if (t0 && t1)
	{
		// if ( vlen(self.velocity) > 400 )
		t0 = qbi::vlen(E(G->self)->velocity) > 400.0f;
		if (QI(t0))
		{
			// if (other.classname != "player" || time > self.cu_touch_time) // fix for landing on the player's head
			t0 = QCPP_SNE(E(G->other)->classname, QSTR(53483, "player"));
			if (!QI(t0))
			{
				t1 = G->time > E(G->self)->cu_touch_time;
			}
			if (t0 || t1)
			{
				// if (other.classname == "player")
				if (QCPP_SEQ(E(G->other)->classname, QSTR(53483, "player")))
				{
					// self.cu_touch_time = time + 0.2;
					game::self ().set (&qfields::cu_touch_time, G->time + 0.200000003f);
					// self.cu_cnt = cu_max(0, self.cu_cnt - 1);
					F(OFS_RETURN) = qc::cu_max(0.0f, E(G->self)->cu_cnt - 1.0f);
					game::self ().set (&qfields::cu_cnt, F(OFS_RETURN));
				}
				// self.cu_rad_time = time + 60;
				game::self ().set (&qfields::cu_rad_time, G->time + 60.0f);
				// cu_ldmg = 10 + 10*random();
				t0 = 10.0f * qbi::random();
				cu_ldmg = 10.0f + t0;
				// cu_T_Damage (other, self, self, cu_ldmg);
				qc::cu_T_Damage(G->other.ofs (), G->self.ofs (), G->self.ofs (), cu_ldmg, 0.0f);
				// sound (self, cu_CHAN_WEAPON, "blob/hit1.wav", 1, cu_ATTN_NORM);
				qc::sound(G->self.ofs (), G->TRUE_, QSTR(62045, "blob/hit1.wav"), 1.0f, G->TRUE_);
			}
			// else
			// sound (self, cu_CHAN_WEAPON, "blob/land1.wav", 1, cu_ATTN_NORM);
		}
	}
	else
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(62046, "blob/land1.wav"), 1.0f, G->TRUE_);
		// cu_Tar_JumpTouchGround();
	}
	qc::cu_Tar_JumpTouchGround();
	// }
}

// copper/cu_m_tarbaby.qc:206
void cu_tbaby_fly1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_fly1, 2);
	// void() cu_tbaby_fly1  =[ $fly1, cu_tbaby_fly2 ] {}
	QCPP_STATE(56.0f, G->cu_tbaby_fly2);
}

// copper/cu_m_tarbaby.qc:207
void cu_tbaby_fly2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_fly2, 2);
	// void() cu_tbaby_fly2  =[ $fly2, cu_tbaby_fly3 ] {}
	QCPP_STATE(57.0f, G->cu_tbaby_fly3);
}

// copper/cu_m_tarbaby.qc:208
void cu_tbaby_fly3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_fly3, 2);
	// void() cu_tbaby_fly3  =[ $fly3, cu_tbaby_fly4 ] {}
	QCPP_STATE(58.0f, G->cu_tbaby_fly4);
}

// copper/cu_m_tarbaby.qc:209
void cu_tbaby_fly4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_fly4, 8);
	const Ent self = game::self ();
	// void() cu_tbaby_fly4  =[ $fly4, cu_tbaby_fly1 ]
	QCPP_STATE(59.0f, G->cu_tbaby_fly1);
	// self.delay = self.delay + 1;
	self.set (&qfields::delay, self->delay + 1.0f);
	// if (self.delay == 4)
	if (self->delay == 4.0f)
	{
		// cu_tbaby_jump1 ();
		qc::cu_tbaby_jump1();
	}
	// }
}

// copper/cu_m_tarbaby.qc:219
void cu_tbaby_jump1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_jump1, 2);
	// void() cu_tbaby_jump1  =[ $jump1, cu_tbaby_jump2  ] {cu_nmfast(); cu_ai_face();}
	QCPP_STATE(50.0f, G->cu_tbaby_jump2);
	QCPP_CALL(823170, 0, qct::cu_nmfast);
	QCPP_CALL(823171, 0, qct::cu_ai_face);
}

// copper/cu_m_tarbaby.qc:220
void cu_tbaby_jump2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_jump2, 2);
	// void() cu_tbaby_jump2  =[ $jump2, cu_tbaby_jump3  ] {cu_nmfast(); cu_ai_face();}
	QCPP_STATE(51.0f, G->cu_tbaby_jump3);
	QCPP_CALL(823174, 0, qct::cu_nmfast);
	QCPP_CALL(823175, 0, qct::cu_ai_face);
}

// copper/cu_m_tarbaby.qc:221
void cu_tbaby_jump3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_jump3, 2);
	// void() cu_tbaby_jump3  =[ $jump3, cu_tbaby_jump4  ] {cu_nmfast(); cu_ai_face();}
	QCPP_STATE(52.0f, G->cu_tbaby_jump4);
	QCPP_CALL(823178, 0, qct::cu_nmfast);
	QCPP_CALL(823179, 0, qct::cu_ai_face);
}

// copper/cu_m_tarbaby.qc:222
void cu_tbaby_jump4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_jump4, 2);
	// void() cu_tbaby_jump4  =[ $jump4, cu_tbaby_jump5  ] {cu_nmfast(); cu_ai_face();}
	QCPP_STATE(53.0f, G->cu_tbaby_jump5);
	QCPP_CALL(823182, 0, qct::cu_nmfast);
	QCPP_CALL(823183, 0, qct::cu_ai_face);
}

// copper/cu_m_tarbaby.qc:223
void cu_tbaby_jump5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_jump5, 7);
	const Ent self = game::self ();
	float t1;
	int t0;
	// void() cu_tbaby_jump5  =[ $jump5, cu_tbaby_jump6  ]
	QCPP_STATE(54.0f, G->cu_tbaby_jump6);
	// self.movetype = cu_MOVETYPE_BOUNCE;
	self.set (&qfields::movetype, G->MOVETYPE_BOUNCE_);
	// self.touch = cu_Tar_JumpTouch;
	self.set (&qfields::touch, G->cu_Tar_JumpTouch);
	// makevectors (self.angles);
	QBUILTIN(qb::makevectors, self->angles);
	// self.velocity = v_forward * 600 + '0 0 200';
	self.set (&qfields::velocity, (G->v_forward * 600.0f) + glm::vec3(0.0f, 0.0f, 200.0f));
	// self.velocity_z = self.velocity_z + random()*150;
	t0 = QI(self->velocity.z);
	t1 = qbi::random() * 150.0f;
	t0 = QI(QF(t0) + t1);
	QSETF(G->self, fld::velocity_z, 823200, QF(t0));
	// if (self.flags & cu_FL_ONGROUND)
	if ((float)((int)self->flags & (int)G->FL_ONGROUND_) != 0.0f)
	{
		// self.flags = self.flags - cu_FL_ONGROUND;
		self.set (&qfields::flags, self->flags - G->FL_ONGROUND_);
	}
	// if (!cu_tar_visible(self.enemy))
	t0 = QI(qc::cu_tar_visible(QI(self->enemy.bits ())));
	if (!t0)
	{
		// self.cu_cnt = self.cu_cnt + 1;
		self.set (&qfields::cu_cnt, self->cu_cnt + 1.0f);
	}
	// self.delay = 0;
	self.set (&qfields::delay, 0.0f);
	// self.cu_rad_time = time + 60;
	self.set (&qfields::cu_rad_time, G->time + 60.0f);
	// }
}

// copper/cu_m_tarbaby.qc:240
void cu_tbaby_jump6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_jump6, 2);
	// void() cu_tbaby_jump6 =[ $jump6,cu_tbaby_fly1 ] {}
	QCPP_STATE(55.0f, G->cu_tbaby_fly1);
}

// copper/cu_m_tarbaby.qc:247
void cu_tbaby_pain (int cu_attacker, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_pain, 5);
	const Ent self = game::self ();
	float t0;
	int t1;
	// self.cu_rad_time = time + 60;
	self.set (&qfields::cu_rad_time, G->time + 60.0f);
	// if (cu_has_invis(cu_attacker) && self.cu_pain_finished < time)
	t0 = qc::cu_has_invis(cu_attacker);
	t1 = QI(t0 != 0.0f);
	if (t1)
	{
		t1 = QI(self->cu_pain_finished < G->time);
	}
	if (t0 && QF(t1))
	{
		// self.cu_pain_finished = time + 1;
		self.set (&qfields::cu_pain_finished, G->time + 1.0f);
		// self.cu_cnt = cu_Tar_Max();
		F(OFS_RETURN) = qc::cu_Tar_Max();
		self.set (&qfields::cu_cnt, F(OFS_RETURN));
		// cu_tbaby_jump1();
		qc::cu_tbaby_jump1();
		// return;
		return;
	}
	// self.cu_cnt = 0;
	self.set (&qfields::cu_cnt, 0.0f);
	// }
}

// copper/cu_m_tarbaby.qc:262
void cu_tbaby_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_die1, 4);
	const Ent self = game::self ();
	// void() cu_tbaby_die1 =[ $exp,  cu_tbaby_die2 ] {
	QCPP_STATE(60.0f, G->cu_tbaby_die2);
	// self.takedamage = cu_DAMAGE_NO;
	self.set (&qfields::takedamage, 0.0f);
	// }
}

// copper/cu_m_tarbaby.qc:265
void cu_tbaby_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_die2, 7);
	// void() cu_tbaby_die2 =[ $exp,  cu_tbaby_run1 ]
	QCPP_STATE(60.0f, G->cu_tbaby_run1);
	// cu_T_RadiusDamage (self, self, 120, world, cu_DMGTYPE_EXPLOSION );
	I(OFS_PARM0) = G->self.ofs ();
	I(OFS_PARM1) = G->self.ofs ();
	F(OFS_PARM2) = 120.0f;
	I(OFS_PARM3) = G->world.ofs ();
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(823259, 5, qct::cu_T_RadiusDamage);
	// sound (self, cu_CHAN_VOICE, "blob/death1.wav", 1, cu_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->VR_ATT_DAGGER_;
	I(OFS_PARM2) = QSTR(62050, "blob/death1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(823265, 5, qct::sound);
	// cu_BecomeTarExplosion ();
	QCPP_CALL(823266, 0, qct::cu_BecomeTarExplosion);
	// }
}

// copper/cu_m_tarbaby.qc:275
float cu_tbaby_check_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_tbaby_check_attack, 2);
	const Ent self = game::self ();
	float cu_chance, t0;
	// if (cu_has_invis(self.enemy)) return cu_FALSE;
	t0 = qc::cu_has_invis(QI(self->enemy.bits ())) != 0.0f;
	if (QI(t0))
	{
		return 0.0f;
	}
	// if (time < self.cu_attack_finished) return cu_FALSE;
	if (G->time < self->cu_attack_finished)
	{
		return 0.0f;
	}
	// if (cu_enemy_range >= cu_RANGE_FAR) return cu_FALSE;
	if (G->cu_enemy_range >= G->QVR_HS_LEFT_SHOULDER_HOLSTER_)
	{
		return 0.0f;
	}
	// if (!cu_CheckClearAttack()) return cu_FALSE;
	t0 = qc::cu_CheckClearAttack();
	if (!QI(t0))
	{
		return 0.0f;
	}
	// if (cu_enemy_range == cu_RANGE_MELEE)
	if (G->cu_enemy_range == G->cVR_OffHand)
	{
		// cu_chance = 0.9;
		cu_chance = 0.899999976f;
		// self.cu_attack_finished = 0;
		self.set (&qfields::cu_attack_finished, 0.0f);
		// else if (cu_enemy_range == cu_RANGE_NEAR)
	}
	else if (G->cu_enemy_range == G->TRUE_)
	{
		// cu_chance = 0.4;
		cu_chance = 0.400000006f;
		// else if (cu_enemy_range == cu_RANGE_MID)
	}
	else if (G->cu_enemy_range == G->VR_ATT_DAGGER_)
	{
		// cu_chance = 0.1;
		cu_chance = 0.100000001f;
		// else
		// cu_chance = 0;
	}
	else
	{
		cu_chance = 0.0f;
		// if (random() < cu_chance)
	}
	t0 = qbi::random() < cu_chance;
	if (QI(t0))
	{
		// self.cu_attack_state = cu_AS_MISSILE;
		self.set (&qfields::cu_attack_state, G->QVR_HS_RIGHT_SHOULDER_HOLSTER_);
		// cu_ai_attack_finished (2*random());
		qc::cu_ai_attack_finished(2.0f * qbi::random());
		// return cu_TRUE;
		return G->TRUE_;
	}
	// return cu_FALSE;
	return 0.0f;
}

// copper/cu_m_tarbaby.qc:309
void cu_monster_tarbaby_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_tarbaby_spawn, 7);
	// self.classname = "monster_tarbaby";
	game::self ().set (&qfields::classname, game::Str (QSTR(53521, "monster_tarbaby")));
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/tarbaby.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(56450, "progs/tarbaby.mdl"));
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.health = 80;
	game::self ().set (&qfields::health, 80.0f);
	// self.yaw_speed = 30;
	game::self ().set (&qfields::yaw_speed, 30.0f);
	// self.cu_customflags |= cu_CFL_MELEEONLY;
	game::self ().set (&qfields::cu_customflags, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	// self.cu_th_stand = cu_tbaby_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_tbaby_stand1);
	// self.cu_th_walk = cu_tbaby_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_tbaby_walk1);
	// self.cu_th_run = cu_tbaby_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_tbaby_run1);
	// self.cu_th_missile = cu_tbaby_jump1;
	game::self ().set (&qfields::cu_th_missile, G->cu_tbaby_jump1);
	// self.cu_th_melee = cu_tbaby_jump1;
	game::self ().set (&qfields::cu_th_melee, G->cu_tbaby_jump1);
	// self.cu_th_die = cu_tbaby_die1;
	game::self ().set (&qfields::cu_th_die, G->cu_tbaby_die1);
	// self.cu_th_checkattack = cu_tbaby_check_attack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_tbaby_check_attack);
	// self.cu_th_pain = cu_tbaby_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_tbaby_pain);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was slimed by a Spawn";
		game::self ().set (&qfields::deathtype, game::Str (QSTR(76082, "was slimed by a Spawn")));
	}
	// cu_walkmonster_start ();
	qc::cu_walkmonster_start();
	// }
}

// copper/cu_m_tarbaby.qc:338
void cu_monster_tarbaby_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_tarbaby_spawner, 2);
	// void() cu_monster_tarbaby_spawner = {cu_mon_spawner_use(cu_monster_tarbaby_spawn);}
	I(OFS_PARM0) = G->cu_monster_tarbaby_spawn.num ();
	QCPP_CALL(823352, 1, qct::cu_mon_spawner_use);
}

/*cu:QUAKED monster_tarbaby (1 0 0) (-16 -16 -24) (16 16 24) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Spawn (Tarbaby), 80 health points.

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
// copper/cu_m_tarbaby.qc:360
void cu_monster_tarbaby ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_tarbaby, 1);
	float t0;
	// if (!cu_SUB_ShouldSpawn()) return;
	t0 = qc::cu_SUB_ShouldSpawn();
	if (!QI(t0))
	{
		return;
	}
	// if (cu_nomonster()) return;
	t0 = qc::cu_nomonster() != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// if (deathmatch)
	if (G->deathmatch != 0.0f)
	{
		// remove(self);
		QBUILTIN(qb::remove, G->self);
		// return;
		return;
	}
	// precache_model2 ("progs/tarbaby.mdl");
	QBUILTIN(qb::precache_model2, QSTR(56450, "progs/tarbaby.mdl"));
	// precache_sound2 ("blob/death1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62050, "blob/death1.wav"));
	// precache_sound2 ("blob/hit1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62045, "blob/hit1.wav"));
	// precache_sound2 ("blob/land1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(62046, "blob/land1.wav"));
	// precache_sound2 ("blob/sight1.wav");
	QBUILTIN(qb::precache_sound2, QSTR(53641, "blob/sight1.wav"));
	// precache_sound2 ("blob/idle.wav");
	QBUILTIN(qb::precache_sound2, QSTR(76081, "blob/idle.wav"));
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.health = 80;
	game::self ().set (&qfields::health, 80.0f);
	// if ( cu_monster_spawnsetup( cu_monster_tarbaby_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_tarbaby_spawner.num ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_tarbaby_spawn();
	qc::cu_monster_tarbaby_spawn();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_tbaby_idle ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_idle ();
	QCPP_DONEG();
}
void cu_tbaby_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_stand1 ();
	QCPP_DONEG();
}
void cu_tbaby_hang1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_hang1 ();
	QCPP_DONEG();
}
void cu_tbaby_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk1 ();
	QCPP_DONEG();
}
void cu_tbaby_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk2 ();
	QCPP_DONEG();
}
void cu_tbaby_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk3 ();
	QCPP_DONEG();
}
void cu_tbaby_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk4 ();
	QCPP_DONEG();
}
void cu_tbaby_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk5 ();
	QCPP_DONEG();
}
void cu_tbaby_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk6 ();
	QCPP_DONEG();
}
void cu_tbaby_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk7 ();
	QCPP_DONEG();
}
void cu_tbaby_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk8 ();
	QCPP_DONEG();
}
void cu_tbaby_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk9 ();
	QCPP_DONEG();
}
void cu_tbaby_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk10 ();
	QCPP_DONEG();
}
void cu_tbaby_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk11 ();
	QCPP_DONEG();
}
void cu_tbaby_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk12 ();
	QCPP_DONEG();
}
void cu_tbaby_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk13 ();
	QCPP_DONEG();
}
void cu_tbaby_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk14 ();
	QCPP_DONEG();
}
void cu_tbaby_walk15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk15 ();
	QCPP_DONEG();
}
void cu_tbaby_walk16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk16 ();
	QCPP_DONEG();
}
void cu_tbaby_walk17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk17 ();
	QCPP_DONEG();
}
void cu_tbaby_walk18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk18 ();
	QCPP_DONEG();
}
void cu_tbaby_walk19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk19 ();
	QCPP_DONEG();
}
void cu_tbaby_walk20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk20 ();
	QCPP_DONEG();
}
void cu_tbaby_walk21 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk21 ();
	QCPP_DONEG();
}
void cu_tbaby_walk22 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk22 ();
	QCPP_DONEG();
}
void cu_tbaby_walk23 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk23 ();
	QCPP_DONEG();
}
void cu_tbaby_walk24 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk24 ();
	QCPP_DONEG();
}
void cu_tbaby_walk25 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_walk25 ();
	QCPP_DONEG();
}
void cu_tbaby_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run1 ();
	QCPP_DONEG();
}
void cu_tbaby_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run2 ();
	QCPP_DONEG();
}
void cu_tbaby_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run3 ();
	QCPP_DONEG();
}
void cu_tbaby_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run4 ();
	QCPP_DONEG();
}
void cu_tbaby_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run5 ();
	QCPP_DONEG();
}
void cu_tbaby_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run6 ();
	QCPP_DONEG();
}
void cu_tbaby_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run7 ();
	QCPP_DONEG();
}
void cu_tbaby_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run8 ();
	QCPP_DONEG();
}
void cu_tbaby_run9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run9 ();
	QCPP_DONEG();
}
void cu_tbaby_run10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run10 ();
	QCPP_DONEG();
}
void cu_tbaby_run11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run11 ();
	QCPP_DONEG();
}
void cu_tbaby_run12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run12 ();
	QCPP_DONEG();
}
void cu_tbaby_run13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run13 ();
	QCPP_DONEG();
}
void cu_tbaby_run14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run14 ();
	QCPP_DONEG();
}
void cu_tbaby_run15 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run15 ();
	QCPP_DONEG();
}
void cu_tbaby_run16 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run16 ();
	QCPP_DONEG();
}
void cu_tbaby_run17 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run17 ();
	QCPP_DONEG();
}
void cu_tbaby_run18 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run18 ();
	QCPP_DONEG();
}
void cu_tbaby_run19 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run19 ();
	QCPP_DONEG();
}
void cu_tbaby_run20 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run20 ();
	QCPP_DONEG();
}
void cu_tbaby_run21 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run21 ();
	QCPP_DONEG();
}
void cu_tbaby_run22 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run22 ();
	QCPP_DONEG();
}
void cu_tbaby_run23 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run23 ();
	QCPP_DONEG();
}
void cu_tbaby_run24 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run24 ();
	QCPP_DONEG();
}
void cu_tbaby_run25 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_run25 ();
	QCPP_DONEG();
}
void cu_tar_visible ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_tar_visible (I(OFS_PARM0));
}
void cu_Tar_Max ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_Tar_Max ();
}
void cu_Tar_Forget ()
{
	float *const qg = qcvm->globals;
	qc::cu_Tar_Forget ();
	QCPP_DONEG();
}
void cu_Tar_JumpTouchGround ()
{
	float *const qg = qcvm->globals;
	qc::cu_Tar_JumpTouchGround ();
	QCPP_DONEG();
}
void cu_Tar_JumpTouch ()
{
	float *const qg = qcvm->globals;
	qc::cu_Tar_JumpTouch ();
	QCPP_DONEG();
}
void cu_tbaby_fly1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_fly1 ();
	QCPP_DONEG();
}
void cu_tbaby_fly2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_fly2 ();
	QCPP_DONEG();
}
void cu_tbaby_fly3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_fly3 ();
	QCPP_DONEG();
}
void cu_tbaby_fly4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_fly4 ();
	QCPP_DONEG();
}
void cu_tbaby_jump1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_jump1 ();
	QCPP_DONEG();
}
void cu_tbaby_jump2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_jump2 ();
	QCPP_DONEG();
}
void cu_tbaby_jump3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_jump3 ();
	QCPP_DONEG();
}
void cu_tbaby_jump4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_jump4 ();
	QCPP_DONEG();
}
void cu_tbaby_jump5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_jump5 ();
	QCPP_DONEG();
}
void cu_tbaby_jump6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_jump6 ();
	QCPP_DONEG();
}
void cu_tbaby_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_tbaby_die1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_die1 ();
	QCPP_DONEG();
}
void cu_tbaby_die2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_tbaby_die2 ();
	QCPP_DONEG();
}
void cu_tbaby_check_attack ()
{
	float *const qg = qcvm->globals;
	F(OFS_RETURN) = qc::cu_tbaby_check_attack ();
}
void cu_monster_tarbaby_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_tarbaby_spawn ();
	QCPP_DONEG();
}
void cu_monster_tarbaby_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_tarbaby_spawner ();
	QCPP_DONEG();
}
void cu_monster_tarbaby ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_tarbaby ();
	QCPP_DONEG();
}
} // namespace qct
