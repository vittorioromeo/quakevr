// cu_m_knight.cpp -- the game code of QuakeC's copper/cu_m_knight.qc, as C++ (converted at the source switch, 2026-11-29:
// docs/vr-port/QC_TO_CPP.md; the QuakeC line above each statement is kept as a comment).
#include "game_rt.h"
#include "decls/copper_cu_m_knight.h"
#include "decls/copper_cu.h"
#include "decls/frikbot.h"
#include "gview/copper/cu_m_knight.h"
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
constexpr int setmodel = 4;
constexpr int setsize = 5;
constexpr int remove = 14;
constexpr int precache_model = 19;
constexpr int precache_sound = 18;
} // namespace qb
// the functions' numbers (their game_table.cpp lines): their VM frames (game_ent.h's FnFrame)
namespace fnum
{
constexpr int cu_knight_stand1 = 23124;
constexpr int cu_knight_stand2 = 23125;
constexpr int cu_knight_stand3 = 23126;
constexpr int cu_knight_stand4 = 23127;
constexpr int cu_knight_stand5 = 23128;
constexpr int cu_knight_stand6 = 23129;
constexpr int cu_knight_stand7 = 23130;
constexpr int cu_knight_stand8 = 23131;
constexpr int cu_knight_stand9 = 23132;
constexpr int cu_knight_walk1 = 23133;
constexpr int cu_knight_walk2 = 23134;
constexpr int cu_knight_walk3 = 23135;
constexpr int cu_knight_walk4 = 23136;
constexpr int cu_knight_walk5 = 23137;
constexpr int cu_knight_walk6 = 23138;
constexpr int cu_knight_walk7 = 23139;
constexpr int cu_knight_walk8 = 23140;
constexpr int cu_knight_walk9 = 23141;
constexpr int cu_knight_walk10 = 23142;
constexpr int cu_knight_walk11 = 23143;
constexpr int cu_knight_walk12 = 23144;
constexpr int cu_knight_walk13 = 23145;
constexpr int cu_knight_walk14 = 23146;
constexpr int cu_knight_run1 = 23147;
constexpr int cu_knight_run2 = 23148;
constexpr int cu_knight_run3 = 23149;
constexpr int cu_knight_run4 = 23150;
constexpr int cu_knight_run5 = 23151;
constexpr int cu_knight_run6 = 23152;
constexpr int cu_knight_run7 = 23153;
constexpr int cu_knight_run8 = 23154;
constexpr int cu_knight_runatk1 = 23155;
constexpr int cu_knight_runatk2 = 23156;
constexpr int cu_knight_runatk3 = 23157;
constexpr int cu_knight_runatk4 = 23158;
constexpr int cu_knight_runatk5 = 23159;
constexpr int cu_knight_runatk6 = 23160;
constexpr int cu_knight_runatk7 = 23161;
constexpr int cu_knight_runatk8 = 23162;
constexpr int cu_knight_runatk9 = 23163;
constexpr int cu_knight_runatk10 = 23164;
constexpr int cu_knight_runatk11 = 23165;
constexpr int cu_knight_atk1 = 23166;
constexpr int cu_knight_atk2 = 23167;
constexpr int cu_knight_atk3 = 23168;
constexpr int cu_knight_atk4 = 23169;
constexpr int cu_knight_atk5 = 23170;
constexpr int cu_knight_atk6 = 23171;
constexpr int cu_knight_atk7 = 23172;
constexpr int cu_knight_atk8 = 23173;
constexpr int cu_knight_atk9 = 23174;
constexpr int cu_knight_atk10 = 23175;
constexpr int cu_knight_attack = 23176;
constexpr int cu_knight_pain1 = 23177;
constexpr int cu_knight_pain2 = 23178;
constexpr int cu_knight_pain3 = 23179;
constexpr int cu_knight_painb1 = 23180;
constexpr int cu_knight_painb2 = 23181;
constexpr int cu_knight_painb3 = 23182;
constexpr int cu_knight_painb4 = 23183;
constexpr int cu_knight_painb5 = 23184;
constexpr int cu_knight_painb6 = 23185;
constexpr int cu_knight_painb7 = 23186;
constexpr int cu_knight_painb8 = 23187;
constexpr int cu_knight_painb9 = 23188;
constexpr int cu_knight_painb10 = 23189;
constexpr int cu_knight_painb11 = 23190;
constexpr int cu_knight_pain = 23191;
constexpr int cu_knight_bow1 = 23192;
constexpr int cu_knight_bow2 = 23193;
constexpr int cu_knight_bow3 = 23194;
constexpr int cu_knight_bow4 = 23195;
constexpr int cu_knight_bow5 = 23196;
constexpr int cu_knight_bow6 = 23197;
constexpr int cu_knight_bow7 = 23198;
constexpr int cu_knight_bow8 = 23199;
constexpr int cu_knight_bow9 = 23200;
constexpr int cu_knight_bow10 = 23201;
constexpr int cu_knight_die1 = 23202;
constexpr int cu_knight_die2 = 23203;
constexpr int cu_knight_die3 = 23204;
constexpr int cu_knight_die4 = 23205;
constexpr int cu_knight_die5 = 23206;
constexpr int cu_knight_die6 = 23207;
constexpr int cu_knight_die7 = 23208;
constexpr int cu_knight_die8 = 23209;
constexpr int cu_knight_die9 = 23210;
constexpr int cu_knight_die10 = 23211;
constexpr int cu_knight_dieb1 = 23212;
constexpr int cu_knight_dieb2 = 23213;
constexpr int cu_knight_dieb3 = 23214;
constexpr int cu_knight_dieb4 = 23215;
constexpr int cu_knight_dieb5 = 23216;
constexpr int cu_knight_dieb6 = 23217;
constexpr int cu_knight_dieb7 = 23218;
constexpr int cu_knight_dieb8 = 23219;
constexpr int cu_knight_dieb9 = 23220;
constexpr int cu_knight_dieb10 = 23221;
constexpr int cu_knight_dieb11 = 23222;
constexpr int cu_knight_die = 23223;
constexpr int cu_monster_knight_spawn = 23224;
constexpr int cu_monster_knight_spawner = 23225;
constexpr int cu_monster_knight = 23226;
} // namespace fnum
using game::FnFrame;
using game::Ent;
} // namespace

namespace qc
{

// copper/cu_m_knight.qc:52
void cu_knight_stand1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_stand1, 2);
	// void() cu_knight_stand1 =[ $stand1, cu_knight_stand2 ] {cu_ai_stand();}
	QCPP_STATE(0.0f, G->cu_knight_stand2);
	QCPP_CALL(817959, 0, qct::cu_ai_stand);
}

// copper/cu_m_knight.qc:53
void cu_knight_stand2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_stand2, 2);
	// void() cu_knight_stand2 =[ $stand2, cu_knight_stand3 ] {cu_ai_stand();}
	QCPP_STATE(1.0f, G->cu_knight_stand3);
	QCPP_CALL(817962, 0, qct::cu_ai_stand);
}

// copper/cu_m_knight.qc:54
void cu_knight_stand3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_stand3, 2);
	// void() cu_knight_stand3 =[ $stand3, cu_knight_stand4 ] {cu_ai_stand();}
	QCPP_STATE(2.0f, G->cu_knight_stand4);
	QCPP_CALL(817965, 0, qct::cu_ai_stand);
}

// copper/cu_m_knight.qc:55
void cu_knight_stand4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_stand4, 2);
	// void() cu_knight_stand4 =[ $stand4, cu_knight_stand5 ] {cu_ai_stand();}
	QCPP_STATE(3.0f, G->cu_knight_stand5);
	QCPP_CALL(817968, 0, qct::cu_ai_stand);
}

// copper/cu_m_knight.qc:56
void cu_knight_stand5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_stand5, 2);
	// void() cu_knight_stand5 =[ $stand5, cu_knight_stand6 ] {cu_ai_stand();}
	QCPP_STATE(4.0f, G->cu_knight_stand6);
	QCPP_CALL(817971, 0, qct::cu_ai_stand);
}

// copper/cu_m_knight.qc:57
void cu_knight_stand6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_stand6, 2);
	// void() cu_knight_stand6 =[ $stand6, cu_knight_stand7 ] {cu_ai_stand();}
	QCPP_STATE(5.0f, G->cu_knight_stand7);
	QCPP_CALL(817974, 0, qct::cu_ai_stand);
}

// copper/cu_m_knight.qc:58
void cu_knight_stand7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_stand7, 2);
	// void() cu_knight_stand7 =[ $stand7, cu_knight_stand8 ] {cu_ai_stand();}
	QCPP_STATE(6.0f, G->cu_knight_stand8);
	QCPP_CALL(817977, 0, qct::cu_ai_stand);
}

// copper/cu_m_knight.qc:59
void cu_knight_stand8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_stand8, 2);
	// void() cu_knight_stand8 =[ $stand8, cu_knight_stand9 ] {cu_ai_stand();}
	QCPP_STATE(7.0f, G->cu_knight_stand9);
	QCPP_CALL(817980, 0, qct::cu_ai_stand);
}

// copper/cu_m_knight.qc:60
void cu_knight_stand9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_stand9, 2);
	// void() cu_knight_stand9 =[ $stand9, cu_knight_stand1 ] {cu_ai_stand();}
	QCPP_STATE(8.0f, G->cu_knight_stand1);
	QCPP_CALL(817983, 0, qct::cu_ai_stand);
}

// copper/cu_m_knight.qc:62
void cu_knight_walk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk1, 2);
	bool t0;
	// void() cu_knight_walk1 =[ $walk1,  cu_knight_walk2 ] {
	QCPP_STATE(53.0f, G->cu_knight_walk2);
	// if (random() < 0.2)
	t0 = qbi::random() < 0.200000003f;
	if (t0)
	{
		// sound (self, cu_CHAN_VOICE, "knight/idle.wav", 1,  cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55559, "knight/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_ai_walk(3);}
	qc::cu_ai_walk(3.0f);
}

// copper/cu_m_knight.qc:66
void cu_knight_walk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk2, 3);
	// void() cu_knight_walk2 =[ $walk2,  cu_knight_walk3 ] {cu_ai_walk(2);}
	QCPP_STATE(54.0f, G->cu_knight_walk3);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(818000, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:67
void cu_knight_walk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk3, 3);
	// void() cu_knight_walk3 =[ $walk3,  cu_knight_walk4 ] {cu_ai_walk(3);}
	QCPP_STATE(55.0f, G->cu_knight_walk4);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818004, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:68
void cu_knight_walk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk4, 3);
	// void() cu_knight_walk4 =[ $walk4,  cu_knight_walk5 ] {cu_ai_walk(4);}
	QCPP_STATE(56.0f, G->cu_knight_walk5);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(818008, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:69
void cu_knight_walk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk5, 3);
	// void() cu_knight_walk5 =[ $walk5,  cu_knight_walk6 ] {cu_ai_walk(3);}
	QCPP_STATE(57.0f, G->cu_knight_walk6);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818012, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:70
void cu_knight_walk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk6, 3);
	// void() cu_knight_walk6 =[ $walk6,  cu_knight_walk7 ] {cu_ai_walk(3);}
	QCPP_STATE(58.0f, G->cu_knight_walk7);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818016, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:71
void cu_knight_walk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk7, 3);
	// void() cu_knight_walk7 =[ $walk7,  cu_knight_walk8 ] {cu_ai_walk(3);}
	QCPP_STATE(59.0f, G->cu_knight_walk8);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818020, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:72
void cu_knight_walk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk8, 3);
	// void() cu_knight_walk8 =[ $walk8,  cu_knight_walk9 ] {cu_ai_walk(4);}
	QCPP_STATE(60.0f, G->cu_knight_walk9);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(818024, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:73
void cu_knight_walk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk9, 3);
	// void() cu_knight_walk9 =[ $walk9,  cu_knight_walk10 ] {cu_ai_walk(3);}
	QCPP_STATE(61.0f, G->cu_knight_walk10);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818028, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:74
void cu_knight_walk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk10, 3);
	// void() cu_knight_walk10 =[ $walk10, cu_knight_walk11 ] {cu_ai_walk(3);}
	QCPP_STATE(62.0f, G->cu_knight_walk11);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818032, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:75
void cu_knight_walk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk11, 3);
	// void() cu_knight_walk11 =[ $walk11, cu_knight_walk12 ] {cu_ai_walk(2);}
	QCPP_STATE(63.0f, G->cu_knight_walk12);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(818036, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:76
void cu_knight_walk12 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk12, 3);
	// void() cu_knight_walk12 =[ $walk12, cu_knight_walk13 ] {cu_ai_walk(3);}
	QCPP_STATE(64.0f, G->cu_knight_walk13);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818040, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:77
void cu_knight_walk13 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk13, 3);
	// void() cu_knight_walk13 =[ $walk13, cu_knight_walk14 ] {cu_ai_walk(4);}
	QCPP_STATE(65.0f, G->cu_knight_walk14);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(818044, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:78
void cu_knight_walk14 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_walk14, 3);
	// void() cu_knight_walk14 =[ $walk14, cu_knight_walk1 ] {cu_ai_walk(3);}
	QCPP_STATE(66.0f, G->cu_knight_walk1);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818048, 1, qct::cu_ai_walk);
}

// copper/cu_m_knight.qc:81
void cu_knight_run1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_run1, 2);
	// void() cu_knight_run1 =[ $runb1,  cu_knight_run2 ]
	QCPP_STATE(9.0f, G->cu_knight_run2);
	// if (random() < 0.2 && time > self.cu_show_hostile)
	if (qbi::random() < 0.200000003f && G->time > E(G->self)->cu_show_hostile)
	{
		// sound (self, cu_CHAN_VOICE, "knight/idle.wav", 1,  cu_ATTN_IDLE);
		qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55559, "knight/idle.wav"), 1.0f, G->VR_ATT_DAGGER_);
	}
	// cu_nmfast();
	qc::cu_nmfast();
	// cu_ai_run(16);
	qc::cu_ai_run(16.0f);
	// }
}

// copper/cu_m_knight.qc:89
void cu_knight_run2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_run2, 2);
	// void() cu_knight_run2 =[ $runb2,  cu_knight_run3 ] {cu_nmfast(); cu_ai_run(20);}
	QCPP_STATE(10.0f, G->cu_knight_run3);
	QCPP_CALL(818069, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(818071, 1, qct::cu_ai_run);
}

// copper/cu_m_knight.qc:90
void cu_knight_run3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_run3, 2);
	// void() cu_knight_run3 =[ $runb3,  cu_knight_run4 ] {cu_nmfast(); cu_ai_run(13);}
	QCPP_STATE(11.0f, G->cu_knight_run4);
	QCPP_CALL(818074, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 13.0f;
	QCPP_CALL(818076, 1, qct::cu_ai_run);
}

// copper/cu_m_knight.qc:91
void cu_knight_run4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_run4, 2);
	// void() cu_knight_run4 =[ $runb4,  cu_knight_run5 ] {cu_nmfast(); cu_ai_run(7);}
	QCPP_STATE(12.0f, G->cu_knight_run5);
	QCPP_CALL(818079, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(818081, 1, qct::cu_ai_run);
}

// copper/cu_m_knight.qc:92
void cu_knight_run5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_run5, 2);
	// void() cu_knight_run5 =[ $runb5,  cu_knight_run6 ] {cu_nmfast(); cu_ai_run(16);}
	QCPP_STATE(13.0f, G->cu_knight_run6);
	QCPP_CALL(818084, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 16.0f;
	QCPP_CALL(818086, 1, qct::cu_ai_run);
}

// copper/cu_m_knight.qc:93
void cu_knight_run6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_run6, 2);
	// void() cu_knight_run6 =[ $runb6,  cu_knight_run7 ] {cu_nmfast(); cu_ai_run(20);}
	QCPP_STATE(14.0f, G->cu_knight_run7);
	QCPP_CALL(818089, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 20.0f;
	QCPP_CALL(818091, 1, qct::cu_ai_run);
}

// copper/cu_m_knight.qc:94
void cu_knight_run7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_run7, 2);
	// void() cu_knight_run7 =[ $runb7,  cu_knight_run8 ] {cu_nmfast(); cu_ai_run(14);}
	QCPP_STATE(15.0f, G->cu_knight_run8);
	QCPP_CALL(818094, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 14.0f;
	QCPP_CALL(818096, 1, qct::cu_ai_run);
}

// copper/cu_m_knight.qc:95
void cu_knight_run8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_run8, 2);
	// void() cu_knight_run8 =[ $runb8,  cu_knight_run1 ] {cu_nmfast(); cu_ai_run(6);}
	QCPP_STATE(16.0f, G->cu_knight_run1);
	QCPP_CALL(818099, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 6.0f;
	QCPP_CALL(818101, 1, qct::cu_ai_run);
}

// copper/cu_m_knight.qc:98
void cu_knight_runatk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk1, 2);
	bool t0;
	// void() cu_knight_runatk1 =[ $runattack1,  cu_knight_runatk2 ]
	QCPP_STATE(17.0f, G->cu_knight_runatk2);
	// if (random() > 0.5)
	t0 = qbi::random() > 0.5f;
	if (t0)
	{
		// sound (self, cu_CHAN_WEAPON, "knight/sword2.wav", 1, cu_ATTN_NORM);
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(54237, "knight/sword2.wav"), 1.0f, G->TRUE_);
		// else
		// sound (self, cu_CHAN_WEAPON, "knight/sword1.wav", 1, cu_ATTN_NORM);
	}
	else
	{
		qc::sound(G->self.ofs (), G->TRUE_, QSTR(54513, "knight/sword1.wav"), 1.0f, G->TRUE_);
		// cu_nmfast();
	}
	qc::cu_nmfast();
	// cu_ai_charge(20);
	qc::cu_ai_charge(20.0f);
	// }
}

// copper/cu_m_knight.qc:108
void cu_knight_runatk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk2, 2);
	// void() cu_knight_runatk2 =[ $runattack2, cu_knight_runatk3 ] {cu_nmfast(); cu_ai_charge_side();  }
	QCPP_STATE(18.0f, G->cu_knight_runatk3);
	QCPP_CALL(818125, 0, qct::cu_nmfast);
	QCPP_CALL(818126, 0, qct::cu_ai_charge_side);
}

// copper/cu_m_knight.qc:109
void cu_knight_runatk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk3, 2);
	// void() cu_knight_runatk3 =[ $runattack3, cu_knight_runatk4 ] {cu_nmfast(); cu_ai_charge_side(); }
	QCPP_STATE(19.0f, G->cu_knight_runatk4);
	QCPP_CALL(818129, 0, qct::cu_nmfast);
	QCPP_CALL(818130, 0, qct::cu_ai_charge_side);
}

// copper/cu_m_knight.qc:110
void cu_knight_runatk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk4, 2);
	// void() cu_knight_runatk4 =[ $runattack4, cu_knight_runatk5 ] {cu_nmfast(); cu_ai_charge_side(); }
	QCPP_STATE(20.0f, G->cu_knight_runatk5);
	QCPP_CALL(818133, 0, qct::cu_nmfast);
	QCPP_CALL(818134, 0, qct::cu_ai_charge_side);
}

// copper/cu_m_knight.qc:111
void cu_knight_runatk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk5, 2);
	// void() cu_knight_runatk5 =[ $runattack5, cu_knight_runatk6 ] {cu_nmfast(); cu_ai_melee_side(); }
	QCPP_STATE(21.0f, G->cu_knight_runatk6);
	QCPP_CALL(818137, 0, qct::cu_nmfast);
	QCPP_CALL(818138, 0, qct::cu_ai_melee_side);
}

// copper/cu_m_knight.qc:112
void cu_knight_runatk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk6, 2);
	// void() cu_knight_runatk6 =[ $runattack6, cu_knight_runatk7 ] {cu_nmfast(); cu_ai_melee_side(); }
	QCPP_STATE(22.0f, G->cu_knight_runatk7);
	QCPP_CALL(818141, 0, qct::cu_nmfast);
	QCPP_CALL(818142, 0, qct::cu_ai_melee_side);
}

// copper/cu_m_knight.qc:113
void cu_knight_runatk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk7, 2);
	// void() cu_knight_runatk7 =[ $runattack7, cu_knight_runatk8 ] {cu_nmfast(); cu_ai_melee_side(); }
	QCPP_STATE(23.0f, G->cu_knight_runatk8);
	QCPP_CALL(818145, 0, qct::cu_nmfast);
	QCPP_CALL(818146, 0, qct::cu_ai_melee_side);
}

// copper/cu_m_knight.qc:114
void cu_knight_runatk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk8, 2);
	// void() cu_knight_runatk8 =[ $runattack8, cu_knight_runatk9 ] {cu_nmfast(); cu_ai_melee_side(); }
	QCPP_STATE(24.0f, G->cu_knight_runatk9);
	QCPP_CALL(818149, 0, qct::cu_nmfast);
	QCPP_CALL(818150, 0, qct::cu_ai_melee_side);
}

// copper/cu_m_knight.qc:115
void cu_knight_runatk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk9, 2);
	// void() cu_knight_runatk9 =[ $runattack9, cu_knight_runatk10 ] {cu_nmfast(); cu_ai_melee_side(); }
	QCPP_STATE(25.0f, G->cu_knight_runatk10);
	QCPP_CALL(818153, 0, qct::cu_nmfast);
	QCPP_CALL(818154, 0, qct::cu_ai_melee_side);
}

// copper/cu_m_knight.qc:116
void cu_knight_runatk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk10, 2);
	// void() cu_knight_runatk10 =[ $runattack10, cu_knight_runatk11 ] {cu_nmfast(); cu_ai_charge_side();   }
	QCPP_STATE(26.0f, G->cu_knight_runatk11);
	QCPP_CALL(818157, 0, qct::cu_nmfast);
	QCPP_CALL(818158, 0, qct::cu_ai_charge_side);
}

// copper/cu_m_knight.qc:117
void cu_knight_runatk11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_runatk11, 2);
	// void() cu_knight_runatk11 =[ $runattack11, cu_knight_run1 ] {cu_nmfast(); cu_ai_charge(10); }
	QCPP_STATE(27.0f, G->cu_knight_run1);
	QCPP_CALL(818161, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 10.0f;
	QCPP_CALL(818163, 1, qct::cu_ai_charge);
}

// copper/cu_m_knight.qc:119
void cu_knight_atk1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_atk1, 7);
	// void() cu_knight_atk1 =[ $attackb1,  cu_knight_atk2 ]
	QCPP_STATE(43.0f, G->cu_knight_atk2);
	// sound (self, cu_CHAN_WEAPON, "knight/sword1.wav", 1, cu_ATTN_NORM);
	I(OFS_PARM0) = G->self.ofs ();
	F(OFS_PARM1) = G->TRUE_;
	I(OFS_PARM2) = QSTR(54513, "knight/sword1.wav");
	F(OFS_PARM3) = 1.0f;
	F(OFS_PARM4) = G->TRUE_;
	QCPP_CALL(818171, 5, qct::sound);
	// cu_nmfast();
	QCPP_CALL(818172, 0, qct::cu_nmfast);
	// cu_ai_charge(0);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(818174, 1, qct::cu_ai_charge);
	// }
}

// copper/cu_m_knight.qc:125
void cu_knight_atk2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_atk2, 2);
	// void() cu_knight_atk2 =[ $attackb2,  cu_knight_atk3 ] {cu_nmfast(); cu_ai_charge(7);}
	QCPP_STATE(44.0f, G->cu_knight_atk3);
	QCPP_CALL(818177, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 7.0f;
	QCPP_CALL(818179, 1, qct::cu_ai_charge);
}

// copper/cu_m_knight.qc:126
void cu_knight_atk3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_atk3, 2);
	// void() cu_knight_atk3 =[ $attackb3,  cu_knight_atk4 ] {cu_nmfast(); cu_ai_charge(4);  }
	QCPP_STATE(45.0f, G->cu_knight_atk4);
	QCPP_CALL(818182, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(818184, 1, qct::cu_ai_charge);
}

// copper/cu_m_knight.qc:127
void cu_knight_atk4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_atk4, 2);
	// void() cu_knight_atk4 =[ $attackb4,  cu_knight_atk5 ] {cu_nmfast(); cu_ai_charge(0);}
	QCPP_STATE(46.0f, G->cu_knight_atk5);
	QCPP_CALL(818187, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 0.0f;
	QCPP_CALL(818189, 1, qct::cu_ai_charge);
}

// copper/cu_m_knight.qc:128
void cu_knight_atk5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_atk5, 2);
	// void() cu_knight_atk5 =[ $attackb5,  cu_knight_atk6 ] {cu_nmfast(); cu_ai_charge(3);}
	QCPP_STATE(47.0f, G->cu_knight_atk6);
	QCPP_CALL(818192, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818194, 1, qct::cu_ai_charge);
}

// copper/cu_m_knight.qc:129
void cu_knight_atk6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_atk6, 2);
	// void() cu_knight_atk6 =[ $attackb6,  cu_knight_atk7 ] {cu_nmfast(); cu_ai_charge(4); cu_ai_melee();}
	QCPP_STATE(48.0f, G->cu_knight_atk7);
	QCPP_CALL(818197, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(818199, 1, qct::cu_ai_charge);
	QCPP_CALL(818200, 0, qct::cu_ai_melee);
}

// copper/cu_m_knight.qc:130
void cu_knight_atk7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_atk7, 2);
	// void() cu_knight_atk7 =[ $attackb7,  cu_knight_atk8 ] {cu_nmfast(); cu_ai_charge(1); cu_ai_melee();}
	QCPP_STATE(49.0f, G->cu_knight_atk8);
	QCPP_CALL(818203, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818205, 1, qct::cu_ai_charge);
	QCPP_CALL(818206, 0, qct::cu_ai_melee);
}

// copper/cu_m_knight.qc:131
void cu_knight_atk8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_atk8, 2);
	// void() cu_knight_atk8 =[ $attackb8,  cu_knight_atk9 ] {cu_nmfast(); cu_ai_charge(3); cu_ai_melee();}
	QCPP_STATE(50.0f, G->cu_knight_atk9);
	QCPP_CALL(818209, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818211, 1, qct::cu_ai_charge);
	QCPP_CALL(818212, 0, qct::cu_ai_melee);
}

// copper/cu_m_knight.qc:132
void cu_knight_atk9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_atk9, 2);
	// void() cu_knight_atk9 =[ $attackb9,  cu_knight_atk10] {cu_nmfast(); cu_ai_charge(1);  }
	QCPP_STATE(51.0f, G->cu_knight_atk10);
	QCPP_CALL(818215, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 1.0f;
	QCPP_CALL(818217, 1, qct::cu_ai_charge);
}

// copper/cu_m_knight.qc:133
void cu_knight_atk10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_atk10, 2);
	// void() cu_knight_atk10=[ $attackb10,  cu_knight_run1 ] {cu_nmfast(); cu_ai_charge(5);}
	QCPP_STATE(52.0f, G->cu_knight_run1);
	QCPP_CALL(818220, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(818222, 1, qct::cu_ai_charge);
}

// copper/cu_m_knight.qc:137
void cu_knight_attack ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_attack, 10);
	float t1 = F(87872); // (read before written on a path: the VM's slot)
	float cu_len;
	int t0;
	glm::vec3 v0;
	bool t2;
	// cu_len = vlen(self.enemy.origin+self.enemy.view_ofs - (self.origin+self.view_ofs));
	v0 = E(E(G->self)->enemy)->origin;
	v0 = v0 + E(E(G->self)->enemy)->view_ofs;
	cu_len = qbi::vlen(v0 - (E(G->self)->origin + E(G->self)->view_ofs));
	// if (cu_len < 80 || ( cu_has_invis(self.enemy) && random() > 0.5 ))
	t0 = QI(cu_len < 80.0f);
	if (!t0)
	{
		t1 = qc::cu_has_invis(QI(E(G->self)->enemy.bits ()));
		t2 = t1 != 0.0f;
		if (t2)
		{
			t2 = qbi::random() > 0.5f;
		}
		t1 = t1 && t2;
	}
	if (QF(t0) || t1)
	{
		// cu_knight_atk1 ();
		qc::cu_knight_atk1();
		// }
		return;
	}
	// cu_knight_runatk1 ();
	qc::cu_knight_runatk1();
	// }
}

// copper/cu_m_knight.qc:153
void cu_knight_pain1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_pain1, 2);
	// void() cu_knight_pain1 =[ $pain1,  cu_knight_pain2 ] {cu_nmfast(); cu_ai_nop();  }
	QCPP_STATE(28.0f, G->cu_knight_pain2);
	QCPP_CALL(818252, 0, qct::cu_nmfast);
	QCPP_CALL(818253, 0, qct::cu_ai_nop);
}

// copper/cu_m_knight.qc:154
void cu_knight_pain2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_pain2, 2);
	// void() cu_knight_pain2 =[ $pain2,  cu_knight_pain3 ] {cu_nmfast(); cu_ai_nop(); }
	QCPP_STATE(29.0f, G->cu_knight_pain3);
	QCPP_CALL(818256, 0, qct::cu_nmfast);
	QCPP_CALL(818257, 0, qct::cu_ai_nop);
}

// copper/cu_m_knight.qc:155
void cu_knight_pain3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_pain3, 2);
	// void() cu_knight_pain3 =[ $pain3,  cu_knight_run1 ] {cu_nmfast(); cu_ai_nop(); }
	QCPP_STATE(30.0f, G->cu_knight_run1);
	QCPP_CALL(818260, 0, qct::cu_nmfast);
	QCPP_CALL(818261, 0, qct::cu_ai_nop);
}

// copper/cu_m_knight.qc:157
void cu_knight_painb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb1, 2);
	// void() cu_knight_painb1 =[ $painb1, cu_knight_painb2 ] {cu_nmfast(); cu_ai_nop(); }
	QCPP_STATE(31.0f, G->cu_knight_painb2);
	QCPP_CALL(818264, 0, qct::cu_nmfast);
	QCPP_CALL(818265, 0, qct::cu_ai_nop);
}

// copper/cu_m_knight.qc:158
void cu_knight_painb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb2, 2);
	// void() cu_knight_painb2 =[ $painb2, cu_knight_painb3 ] {cu_nmfast(); cu_ai_painforward(3);}
	QCPP_STATE(32.0f, G->cu_knight_painb3);
	QCPP_CALL(818268, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 3.0f;
	QCPP_CALL(818270, 1, qct::cu_ai_painforward);
}

// copper/cu_m_knight.qc:159
void cu_knight_painb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb3, 2);
	// void() cu_knight_painb3 =[ $painb3, cu_knight_painb4 ] {cu_nmfast(); cu_ai_nop();}
	QCPP_STATE(33.0f, G->cu_knight_painb4);
	QCPP_CALL(818273, 0, qct::cu_nmfast);
	QCPP_CALL(818274, 0, qct::cu_ai_nop);
}

// copper/cu_m_knight.qc:160
void cu_knight_painb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb4, 2);
	// void() cu_knight_painb4 =[ $painb4, cu_knight_painb5 ] {cu_nmfast(); cu_ai_nop();}
	QCPP_STATE(34.0f, G->cu_knight_painb5);
	QCPP_CALL(818277, 0, qct::cu_nmfast);
	QCPP_CALL(818278, 0, qct::cu_ai_nop);
}

// copper/cu_m_knight.qc:161
void cu_knight_painb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb5, 2);
	// void() cu_knight_painb5 =[ $painb5, cu_knight_painb6 ] {cu_nmfast(); cu_ai_painforward(2);}
	QCPP_STATE(35.0f, G->cu_knight_painb6);
	QCPP_CALL(818281, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(818283, 1, qct::cu_ai_painforward);
}

// copper/cu_m_knight.qc:162
void cu_knight_painb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb6, 2);
	// void() cu_knight_painb6 =[ $painb6, cu_knight_painb7 ] {cu_nmfast(); cu_ai_painforward(4);}
	QCPP_STATE(36.0f, G->cu_knight_painb7);
	QCPP_CALL(818286, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 4.0f;
	QCPP_CALL(818288, 1, qct::cu_ai_painforward);
}

// copper/cu_m_knight.qc:163
void cu_knight_painb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb7, 2);
	// void() cu_knight_painb7 =[ $painb7, cu_knight_painb8 ] {cu_nmfast(); cu_ai_painforward(2);}
	QCPP_STATE(37.0f, G->cu_knight_painb8);
	QCPP_CALL(818291, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 2.0f;
	QCPP_CALL(818293, 1, qct::cu_ai_painforward);
}

// copper/cu_m_knight.qc:164
void cu_knight_painb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb8, 2);
	// void() cu_knight_painb8 =[ $painb8, cu_knight_painb9 ] {cu_nmfast(); cu_ai_painforward(5);}
	QCPP_STATE(38.0f, G->cu_knight_painb9);
	QCPP_CALL(818296, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(818298, 1, qct::cu_ai_painforward);
}

// copper/cu_m_knight.qc:165
void cu_knight_painb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb9, 2);
	// void() cu_knight_painb9 =[ $painb9, cu_knight_painb10 ] {cu_nmfast(); cu_ai_painforward(5);}
	QCPP_STATE(39.0f, G->cu_knight_painb10);
	QCPP_CALL(818301, 0, qct::cu_nmfast);
	F(OFS_PARM0) = 5.0f;
	QCPP_CALL(818303, 1, qct::cu_ai_painforward);
}

// copper/cu_m_knight.qc:166
void cu_knight_painb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb10, 2);
	// void() cu_knight_painb10 =[ $painb10, cu_knight_painb11 ] {cu_nmfast(); cu_ai_nop();}
	QCPP_STATE(40.0f, G->cu_knight_painb11);
	QCPP_CALL(818306, 0, qct::cu_nmfast);
	QCPP_CALL(818307, 0, qct::cu_ai_nop);
}

// copper/cu_m_knight.qc:167
void cu_knight_painb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_painb11, 2);
	// void() cu_knight_painb11 =[ $painb11, cu_knight_run1 ] {cu_nmfast(); cu_ai_nop();}
	QCPP_STATE(41.0f, G->cu_knight_run1);
	QCPP_CALL(818310, 0, qct::cu_nmfast);
	QCPP_CALL(818311, 0, qct::cu_ai_nop);
}

// copper/cu_m_knight.qc:170
void cu_knight_pain (int, float)
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_pain, 3);
	const Ent self = game::self ();
	float cu_r;
	// if (self.cu_pain_finished > time)
	if (self->cu_pain_finished > G->time)
	{
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "knight/khurt.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55558, "knight/khurt.wav"), 1.0f, G->TRUE_);
	// cu_r = random();
	cu_r = qbi::random();
	// if (cu_r < 0.85)
	if (cu_r < 0.850000024f)
	{
		// cu_knight_pain1 ();
		qc::cu_knight_pain1();
		// else
		// cu_knight_painb1 ();
	}
	else
	{
		qc::cu_knight_painb1();
		// cu_PainFinished(1);
	}
	qc::cu_PainFinished(1.0f);
	// }
}

// copper/cu_m_knight.qc:188
void cu_knight_bow1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_bow1, 2);
	// void() cu_knight_bow1 =[ $kneel1, cu_knight_bow2 ] {cu_ai_turn();}
	QCPP_STATE(67.0f, G->cu_knight_bow2);
	QCPP_CALL(818334, 0, qct::cu_ai_turn);
}

// copper/cu_m_knight.qc:189
void cu_knight_bow2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_bow2, 2);
	// void() cu_knight_bow2 =[ $kneel2, cu_knight_bow3 ] {cu_ai_turn();}
	QCPP_STATE(68.0f, G->cu_knight_bow3);
	QCPP_CALL(818337, 0, qct::cu_ai_turn);
}

// copper/cu_m_knight.qc:190
void cu_knight_bow3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_bow3, 2);
	// void() cu_knight_bow3 =[ $kneel3, cu_knight_bow4 ] {cu_ai_turn();}
	QCPP_STATE(69.0f, G->cu_knight_bow4);
	QCPP_CALL(818340, 0, qct::cu_ai_turn);
}

// copper/cu_m_knight.qc:191
void cu_knight_bow4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_bow4, 2);
	// void() cu_knight_bow4 =[ $kneel4, cu_knight_bow5 ] {cu_ai_turn();}
	QCPP_STATE(70.0f, G->cu_knight_bow5);
	QCPP_CALL(818343, 0, qct::cu_ai_turn);
}

// copper/cu_m_knight.qc:193
void cu_knight_bow5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_bow5, 2);
	// void() cu_knight_bow5 =[ $kneel5, cu_knight_bow5 ] {cu_ai_turn();}
	QCPP_STATE(71.0f, G->cu_knight_bow5);
	QCPP_CALL(818346, 0, qct::cu_ai_turn);
}

// copper/cu_m_knight.qc:195
void cu_knight_bow6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_bow6, 2);
	// void() cu_knight_bow6 =[ $kneel4, cu_knight_bow7 ] {cu_ai_turn();}
	QCPP_STATE(70.0f, G->cu_knight_bow7);
	QCPP_CALL(818349, 0, qct::cu_ai_turn);
}

// copper/cu_m_knight.qc:196
void cu_knight_bow7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_bow7, 2);
	// void() cu_knight_bow7 =[ $kneel3, cu_knight_bow8 ] {cu_ai_turn();}
	QCPP_STATE(69.0f, G->cu_knight_bow8);
	QCPP_CALL(818352, 0, qct::cu_ai_turn);
}

// copper/cu_m_knight.qc:197
void cu_knight_bow8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_bow8, 2);
	// void() cu_knight_bow8 =[ $kneel2, cu_knight_bow9 ] {cu_ai_turn();}
	QCPP_STATE(68.0f, G->cu_knight_bow9);
	QCPP_CALL(818355, 0, qct::cu_ai_turn);
}

// copper/cu_m_knight.qc:198
void cu_knight_bow9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_bow9, 2);
	// void() cu_knight_bow9 =[ $kneel1, cu_knight_bow10] {cu_ai_turn();}
	QCPP_STATE(67.0f, G->cu_knight_bow10);
	QCPP_CALL(818358, 0, qct::cu_ai_turn);
}

// copper/cu_m_knight.qc:199
void cu_knight_bow10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_bow10, 2);
	// void() cu_knight_bow10=[ $walk1,  cu_knight_walk1] {cu_ai_turn();}
	QCPP_STATE(53.0f, G->cu_knight_walk1);
	QCPP_CALL(818361, 0, qct::cu_ai_turn);
}

// copper/cu_m_knight.qc:201
void cu_knight_die1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die1, 2);
	// void() cu_knight_die1 =[ $death1, cu_knight_die2 ] {}
	QCPP_STATE(76.0f, G->cu_knight_die2);
}

// copper/cu_m_knight.qc:202
void cu_knight_die2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die2, 2);
	// void() cu_knight_die2 =[ $death2, cu_knight_die3 ] {}
	QCPP_STATE(77.0f, G->cu_knight_die3);
}

// copper/cu_m_knight.qc:203
void cu_knight_die3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die3, 2);
	// void() cu_knight_die3 =[ $death3, cu_knight_die4 ] {}
	QCPP_STATE(78.0f, G->cu_knight_die4);
}

// copper/cu_m_knight.qc:204
void cu_knight_die4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die4, 4);
	const Ent self = game::self ();
	// void() cu_knight_die4 =[ $death4, cu_knight_die5 ] {self.solid = cu_SOLID_NOT;}
	QCPP_STATE(79.0f, G->cu_knight_die5);
	self.set (&qfields::solid, 0.0f);
}

// copper/cu_m_knight.qc:205
void cu_knight_die5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die5, 2);
	// void() cu_knight_die5 =[ $death5, cu_knight_die6 ] {}
	QCPP_STATE(80.0f, G->cu_knight_die6);
}

// copper/cu_m_knight.qc:206
void cu_knight_die6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die6, 2);
	// void() cu_knight_die6 =[ $death6, cu_knight_die7 ] {}
	QCPP_STATE(81.0f, G->cu_knight_die7);
}

// copper/cu_m_knight.qc:207
void cu_knight_die7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die7, 2);
	// void() cu_knight_die7 =[ $death7, cu_knight_die8 ] {}
	QCPP_STATE(82.0f, G->cu_knight_die8);
}

// copper/cu_m_knight.qc:208
void cu_knight_die8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die8, 2);
	// void() cu_knight_die8 =[ $death8, cu_knight_die9 ] {}
	QCPP_STATE(83.0f, G->cu_knight_die9);
}

// copper/cu_m_knight.qc:209
void cu_knight_die9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die9, 2);
	// void() cu_knight_die9 =[ $death9, cu_knight_die10] {}
	QCPP_STATE(84.0f, G->cu_knight_die10);
}

// copper/cu_m_knight.qc:210
void cu_knight_die10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die10, 2);
	// void() cu_knight_die10=[ $death10, cu_SUB_Null ] {}
	QCPP_STATE(85.0f, G->cu_SUB_Null);
}

// copper/cu_m_knight.qc:213
void cu_knight_dieb1 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb1, 2);
	// void() cu_knight_dieb1 =[ $deathb1, cu_knight_dieb2 ] {}
	QCPP_STATE(86.0f, G->cu_knight_dieb2);
}

// copper/cu_m_knight.qc:214
void cu_knight_dieb2 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb2, 2);
	// void() cu_knight_dieb2 =[ $deathb2, cu_knight_dieb3 ] {}
	QCPP_STATE(87.0f, G->cu_knight_dieb3);
}

// copper/cu_m_knight.qc:215
void cu_knight_dieb3 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb3, 2);
	// void() cu_knight_dieb3 =[ $deathb3, cu_knight_dieb4 ] {}
	QCPP_STATE(88.0f, G->cu_knight_dieb4);
}

// copper/cu_m_knight.qc:216
void cu_knight_dieb4 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb4, 4);
	const Ent self = game::self ();
	// void() cu_knight_dieb4 =[ $deathb4, cu_knight_dieb5 ] {self.solid = cu_SOLID_NOT;}
	QCPP_STATE(89.0f, G->cu_knight_dieb5);
	self.set (&qfields::solid, 0.0f);
}

// copper/cu_m_knight.qc:217
void cu_knight_dieb5 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb5, 2);
	// void() cu_knight_dieb5 =[ $deathb5, cu_knight_dieb6 ] {}
	QCPP_STATE(90.0f, G->cu_knight_dieb6);
}

// copper/cu_m_knight.qc:218
void cu_knight_dieb6 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb6, 2);
	// void() cu_knight_dieb6 =[ $deathb6, cu_knight_dieb7 ] {}
	QCPP_STATE(91.0f, G->cu_knight_dieb7);
}

// copper/cu_m_knight.qc:219
void cu_knight_dieb7 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb7, 2);
	// void() cu_knight_dieb7 =[ $deathb7, cu_knight_dieb8 ] {}
	QCPP_STATE(92.0f, G->cu_knight_dieb8);
}

// copper/cu_m_knight.qc:220
void cu_knight_dieb8 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb8, 2);
	// void() cu_knight_dieb8 =[ $deathb8, cu_knight_dieb9 ] {}
	QCPP_STATE(93.0f, G->cu_knight_dieb9);
}

// copper/cu_m_knight.qc:221
void cu_knight_dieb9 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb9, 2);
	// void() cu_knight_dieb9 =[ $deathb9, cu_knight_dieb10 ] {}
	QCPP_STATE(94.0f, G->cu_knight_dieb10);
}

// copper/cu_m_knight.qc:222
void cu_knight_dieb10 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb10, 2);
	// void() cu_knight_dieb10 = [ $deathb10, cu_knight_dieb11 ] {}
	QCPP_STATE(95.0f, G->cu_knight_dieb11);
}

// copper/cu_m_knight.qc:223
void cu_knight_dieb11 ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_dieb11, 2);
	// void() cu_knight_dieb11 = [ $deathb11, cu_SUB_Null  ] {}
	QCPP_STATE(96.0f, G->cu_SUB_Null);
}

// copper/cu_m_knight.qc:227
void cu_knight_die ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_knight_die, 3);
	const Ent self = game::self ();
	float t0;
	// if (self.health < -40)
	if (self->health < -40.0f)
	{
		// cu_Gib ("progs/h_knight.mdl", self.health);
		qc::cu_Gib(QSTR(53711, "progs/h_knight.mdl"), self->health);
		// return;
		return;
	}
	// sound (self, cu_CHAN_VOICE, "knight/kdeath.wav", 1, cu_ATTN_NORM);
	qc::sound(G->self.ofs (), G->VR_ATT_DAGGER_, QSTR(55557, "knight/kdeath.wav"), 1.0f, G->TRUE_);
	// if (random() < 0.5)
	t0 = qbi::random() < 0.5f;
	if (QI(t0))
	{
		// cu_knight_die1 ();
		qc::cu_knight_die1();
		// }
		return;
	}
	// cu_knight_dieb1 ();
	qc::cu_knight_dieb1();
	// }
}

// copper/cu_m_knight.qc:246
void cu_monster_knight_spawn ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_knight_spawn, 7);
	// self.classname = "monster_knight";
	game::self ().set (&qfields::classname, game::Str (QSTR(53524, "monster_knight")));
	// self.solid = cu_SOLID_SLIDEBOX;
	game::self ().set (&qfields::solid, G->QVR_HS_LEFT_SHOULDER_HOLSTER_);
	// setmodel (self, "progs/knight.mdl");
	QBUILTIN(qb::setmodel, G->self, QSTR(55473, "progs/knight.mdl"));
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// self.health = 72;
	game::self ().set (&qfields::health, 72.0f);
	// self.cu_customflags |= cu_CFL_MELEEONLY;
	game::self ().set (&qfields::cu_customflags, (float)((int)E(G->self)->cu_customflags | (int)G->QVR_VRBITS0_OFFHAND_RELOADFLICKING_));
	// self.cu_th_stand = cu_knight_stand1;
	game::self ().set (&qfields::cu_th_stand, G->cu_knight_stand1);
	// self.cu_th_walk = cu_knight_walk1;
	game::self ().set (&qfields::cu_th_walk, G->cu_knight_walk1);
	// self.cu_th_run = cu_knight_run1;
	game::self ().set (&qfields::cu_th_run, G->cu_knight_run1);
	// self.cu_th_melee = cu_knight_attack;
	game::self ().set (&qfields::cu_th_melee, G->cu_knight_attack);
	// self.cu_th_pain = cu_knight_pain;
	game::self ().set (&qfields::cu_th_pain, G->cu_knight_pain);
	// self.cu_th_die = cu_knight_die;
	game::self ().set (&qfields::cu_th_die, G->cu_knight_die);
	// self.cu_th_checkattack = cu_CheckAttack;
	game::self ().set (&qfields::cu_th_checkattack, G->cu_CheckAttack);
	// if (self.deathtype == cu_string_null)
	if (QCPP_SEQ(E(G->self)->deathtype, G->cu_string_null))
	{
		// self.deathtype = "was slashed by a Knight";
		game::self ().set (&qfields::deathtype, game::Str (QSTR(76055, "was slashed by a Knight")));
	}
	// cu_nmspeed(0.075);
	qc::cu_nmspeed(0.075000003f);
	// cu_walkmonster_start ();
	qc::cu_walkmonster_start();
	// }
}

// copper/cu_m_knight.qc:276
void cu_monster_knight_spawner ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_knight_spawner, 2);
	// void() cu_monster_knight_spawner = {cu_mon_spawner_use(cu_monster_knight_spawn);}
	I(OFS_PARM0) = G->cu_monster_knight_spawn.num ();
	QCPP_CALL(818470, 1, qct::cu_mon_spawner_use);
}

/*cu:QUAKED monster_knight (1 0 0) (-16 -16 -24) (16 16 40) AMBUSH ? ? ? TRIGGERED NOTFOG NOTELEFRAG INSTAWAKE
Knight, 72 health points.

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
// copper/cu_m_knight.qc:297
void cu_monster_knight ()
{
	QCPP_VM ();
	const FnFrame frame (fnum::cu_monster_knight, 1);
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
	// precache_model ("progs/knight.mdl");
	QBUILTIN(qb::precache_model, QSTR(55473, "progs/knight.mdl"));
	// precache_model ("progs/h_knight.mdl");
	QBUILTIN(qb::precache_model, QSTR(53711, "progs/h_knight.mdl"));
	// precache_sound ("knight/kdeath.wav");
	QBUILTIN(qb::precache_sound, QSTR(55557, "knight/kdeath.wav"));
	// precache_sound ("knight/khurt.wav");
	QBUILTIN(qb::precache_sound, QSTR(55558, "knight/khurt.wav"));
	// precache_sound ("knight/ksight.wav");
	QBUILTIN(qb::precache_sound, QSTR(53629, "knight/ksight.wav"));
	// precache_sound ("knight/sword1.wav");
	QBUILTIN(qb::precache_sound, QSTR(54513, "knight/sword1.wav"));
	// precache_sound ("knight/sword2.wav");
	QBUILTIN(qb::precache_sound, QSTR(54237, "knight/sword2.wav"));
	// precache_sound ("knight/idle.wav");
	QBUILTIN(qb::precache_sound, QSTR(55559, "knight/idle.wav"));
	// self.health = 72;
	game::self ().set (&qfields::health, 72.0f);
	// setsize (self, '-16 -16 -24', '16 16 40');
	QBUILTIN(qb::setsize, G->self, glm::vec3(-16.0f, -16.0f, -24.0f), glm::vec3(16.0f, 16.0f, 40.0f));
	// if ( cu_monster_spawnsetup( cu_monster_knight_spawner ) ) return;
	t0 = qc::cu_monster_spawnsetup(G->cu_monster_knight_spawner.num ()) != 0.0f;
	if (QI(t0))
	{
		return;
	}
	// cu_addmonster(1);
	qc::cu_addmonster(1.0f);
	// cu_monster_knight_spawn();
	qc::cu_monster_knight_spawn();
	// }
}
} // namespace qc

// The function table's entries of the typed functions (the parameters from OFS_PARM*).
namespace qct
{
void cu_knight_stand1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_stand1 ();
	QCPP_DONEG();
}
void cu_knight_stand2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_stand2 ();
	QCPP_DONEG();
}
void cu_knight_stand3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_stand3 ();
	QCPP_DONEG();
}
void cu_knight_stand4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_stand4 ();
	QCPP_DONEG();
}
void cu_knight_stand5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_stand5 ();
	QCPP_DONEG();
}
void cu_knight_stand6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_stand6 ();
	QCPP_DONEG();
}
void cu_knight_stand7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_stand7 ();
	QCPP_DONEG();
}
void cu_knight_stand8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_stand8 ();
	QCPP_DONEG();
}
void cu_knight_stand9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_stand9 ();
	QCPP_DONEG();
}
void cu_knight_walk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk1 ();
	QCPP_DONEG();
}
void cu_knight_walk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk2 ();
	QCPP_DONEG();
}
void cu_knight_walk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk3 ();
	QCPP_DONEG();
}
void cu_knight_walk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk4 ();
	QCPP_DONEG();
}
void cu_knight_walk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk5 ();
	QCPP_DONEG();
}
void cu_knight_walk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk6 ();
	QCPP_DONEG();
}
void cu_knight_walk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk7 ();
	QCPP_DONEG();
}
void cu_knight_walk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk8 ();
	QCPP_DONEG();
}
void cu_knight_walk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk9 ();
	QCPP_DONEG();
}
void cu_knight_walk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk10 ();
	QCPP_DONEG();
}
void cu_knight_walk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk11 ();
	QCPP_DONEG();
}
void cu_knight_walk12 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk12 ();
	QCPP_DONEG();
}
void cu_knight_walk13 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk13 ();
	QCPP_DONEG();
}
void cu_knight_walk14 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_walk14 ();
	QCPP_DONEG();
}
void cu_knight_run1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_run1 ();
	QCPP_DONEG();
}
void cu_knight_run2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_run2 ();
	QCPP_DONEG();
}
void cu_knight_run3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_run3 ();
	QCPP_DONEG();
}
void cu_knight_run4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_run4 ();
	QCPP_DONEG();
}
void cu_knight_run5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_run5 ();
	QCPP_DONEG();
}
void cu_knight_run6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_run6 ();
	QCPP_DONEG();
}
void cu_knight_run7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_run7 ();
	QCPP_DONEG();
}
void cu_knight_run8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_run8 ();
	QCPP_DONEG();
}
void cu_knight_runatk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk1 ();
	QCPP_DONEG();
}
void cu_knight_runatk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk2 ();
	QCPP_DONEG();
}
void cu_knight_runatk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk3 ();
	QCPP_DONEG();
}
void cu_knight_runatk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk4 ();
	QCPP_DONEG();
}
void cu_knight_runatk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk5 ();
	QCPP_DONEG();
}
void cu_knight_runatk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk6 ();
	QCPP_DONEG();
}
void cu_knight_runatk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk7 ();
	QCPP_DONEG();
}
void cu_knight_runatk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk8 ();
	QCPP_DONEG();
}
void cu_knight_runatk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk9 ();
	QCPP_DONEG();
}
void cu_knight_runatk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk10 ();
	QCPP_DONEG();
}
void cu_knight_runatk11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_runatk11 ();
	QCPP_DONEG();
}
void cu_knight_atk1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_atk1 ();
	QCPP_DONEG();
}
void cu_knight_atk2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_atk2 ();
	QCPP_DONEG();
}
void cu_knight_atk3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_atk3 ();
	QCPP_DONEG();
}
void cu_knight_atk4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_atk4 ();
	QCPP_DONEG();
}
void cu_knight_atk5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_atk5 ();
	QCPP_DONEG();
}
void cu_knight_atk6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_atk6 ();
	QCPP_DONEG();
}
void cu_knight_atk7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_atk7 ();
	QCPP_DONEG();
}
void cu_knight_atk8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_atk8 ();
	QCPP_DONEG();
}
void cu_knight_atk9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_atk9 ();
	QCPP_DONEG();
}
void cu_knight_atk10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_atk10 ();
	QCPP_DONEG();
}
void cu_knight_attack ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_attack ();
	QCPP_DONEG();
}
void cu_knight_pain1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_pain1 ();
	QCPP_DONEG();
}
void cu_knight_pain2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_pain2 ();
	QCPP_DONEG();
}
void cu_knight_pain3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_pain3 ();
	QCPP_DONEG();
}
void cu_knight_painb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb1 ();
	QCPP_DONEG();
}
void cu_knight_painb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb2 ();
	QCPP_DONEG();
}
void cu_knight_painb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb3 ();
	QCPP_DONEG();
}
void cu_knight_painb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb4 ();
	QCPP_DONEG();
}
void cu_knight_painb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb5 ();
	QCPP_DONEG();
}
void cu_knight_painb6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb6 ();
	QCPP_DONEG();
}
void cu_knight_painb7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb7 ();
	QCPP_DONEG();
}
void cu_knight_painb8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb8 ();
	QCPP_DONEG();
}
void cu_knight_painb9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb9 ();
	QCPP_DONEG();
}
void cu_knight_painb10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb10 ();
	QCPP_DONEG();
}
void cu_knight_painb11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_painb11 ();
	QCPP_DONEG();
}
void cu_knight_pain ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_pain (I(OFS_PARM0), F(OFS_PARM1));
	QCPP_DONEG();
}
void cu_knight_bow1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_bow1 ();
	QCPP_DONEG();
}
void cu_knight_bow2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_bow2 ();
	QCPP_DONEG();
}
void cu_knight_bow3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_bow3 ();
	QCPP_DONEG();
}
void cu_knight_bow4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_bow4 ();
	QCPP_DONEG();
}
void cu_knight_bow5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_bow5 ();
	QCPP_DONEG();
}
void cu_knight_bow6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_bow6 ();
	QCPP_DONEG();
}
void cu_knight_bow7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_bow7 ();
	QCPP_DONEG();
}
void cu_knight_bow8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_bow8 ();
	QCPP_DONEG();
}
void cu_knight_bow9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_bow9 ();
	QCPP_DONEG();
}
void cu_knight_bow10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_bow10 ();
	QCPP_DONEG();
}
void cu_knight_die1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die1 ();
	QCPP_DONEG();
}
void cu_knight_die2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die2 ();
	QCPP_DONEG();
}
void cu_knight_die3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die3 ();
	QCPP_DONEG();
}
void cu_knight_die4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die4 ();
	QCPP_DONEG();
}
void cu_knight_die5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die5 ();
	QCPP_DONEG();
}
void cu_knight_die6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die6 ();
	QCPP_DONEG();
}
void cu_knight_die7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die7 ();
	QCPP_DONEG();
}
void cu_knight_die8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die8 ();
	QCPP_DONEG();
}
void cu_knight_die9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die9 ();
	QCPP_DONEG();
}
void cu_knight_die10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die10 ();
	QCPP_DONEG();
}
void cu_knight_dieb1 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb1 ();
	QCPP_DONEG();
}
void cu_knight_dieb2 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb2 ();
	QCPP_DONEG();
}
void cu_knight_dieb3 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb3 ();
	QCPP_DONEG();
}
void cu_knight_dieb4 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb4 ();
	QCPP_DONEG();
}
void cu_knight_dieb5 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb5 ();
	QCPP_DONEG();
}
void cu_knight_dieb6 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb6 ();
	QCPP_DONEG();
}
void cu_knight_dieb7 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb7 ();
	QCPP_DONEG();
}
void cu_knight_dieb8 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb8 ();
	QCPP_DONEG();
}
void cu_knight_dieb9 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb9 ();
	QCPP_DONEG();
}
void cu_knight_dieb10 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb10 ();
	QCPP_DONEG();
}
void cu_knight_dieb11 ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_dieb11 ();
	QCPP_DONEG();
}
void cu_knight_die ()
{
	float *const qg = qcvm->globals;
	qc::cu_knight_die ();
	QCPP_DONEG();
}
void cu_monster_knight_spawn ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_knight_spawn ();
	QCPP_DONEG();
}
void cu_monster_knight_spawner ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_knight_spawner ();
	QCPP_DONEG();
}
void cu_monster_knight ()
{
	float *const qg = qcvm->globals;
	qc::cu_monster_knight ();
	QCPP_DONEG();
}
} // namespace qct
